"""Offline identification evidence in a passive stock-ECU SPI CSV capture.
No SPI transmissions, packet generation, response replay or throttle commands.
Only reports packet-local occurrences of known part-number representations.
"""
import argparse
import csv
from decimal import Decimal
import json
import re


def inspect_capture(stream, word_bits, parts):
    if word_bits not in (8, 16):
        raise ValueError('explicit 8-bit or 16-bit MSB-first capture required')
    if not parts or any(type(p) is not int or not 0 < p <= 0xffffffff for p in parts.values()):
        raise ValueError('invalid part number')
    rows = csv.DictReader(stream)
    if not rows.fieldnames or not {'Time [s]', 'Packet ID', 'MOSI', 'MISO'} <= set(rows.fieldnames):
        raise ValueError('expected decoded SPI CSV')
    patterns = {name: {'ascii': str(p).encode('ascii'), 'be32': p.to_bytes(4, 'big')}
                for name, p in parts.items()}
    counts = {name: {'ascii_packets': 0, 'be32_packets': 0} for name in parts}
    seen = set()
    current = None
    previous = None
    payload = bytearray()
    words = 0

    def finish():
        for name, representations in patterns.items():
            for fmt, value in representations.items():
                if value in payload:
                    counts[name][fmt + '_packets'] += 1

    for row in rows:
        t = Decimal(row['Time [s]'])
        packet = row['Packet ID'].strip()
        if not t.is_finite() or (previous is not None and t < previous) or not packet:
            raise ValueError('invalid or nonmonotonic capture record')
        if packet != current:
            if packet in seen:
                raise ValueError('noncontiguous packet ID')
            if current is not None:
                finish()
            seen.add(packet)
            current = packet
            payload.clear()
        for direction in ('MOSI', 'MISO'):
            field = row[direction].strip()
            if not re.fullmatch(r'0[xX][0-9a-fA-F]+', field):
                raise ValueError('explicit hexadecimal SPI words required')
            v = int(field, 16)
            if v >= 1 << word_bits:
                raise ValueError('word exceeds configured width')
            if direction == 'MISO':
                payload.extend(v.to_bytes(word_bits // 8, 'big'))
        previous = t
        words += 1
    if current is None:
        raise ValueError('empty capture')
    finish()
    return {'packet_count': len(seen), 'word_count': words, 'word_bits': word_bits,
            'parts': {n: {'part_number': parts[n], **counts[n]} for n in parts},
            'scope': 'literal receive-only identity candidates; not protocol or safety validation',
            'companion_compatibility_verified': False, 'flash_ready': False}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('csv')
    p.add_argument('--word-bits', required=True, type=int, choices=(8, 16))
    p.add_argument('--slave-os', required=True, type=int)
    p.add_argument('--slave-calibration', required=True, type=int)
    a = p.parse_args()
    with open(a.csv, encoding='utf-8-sig', newline='') as f:
        print(json.dumps(inspect_capture(f, a.word_bits, {'slave_os': a.slave_os, 'slave_calibration': a.slave_calibration}), indent=2))
