"""Passive SPI CSV capture summary; no packet contents emitted or hardware I/O."""
import argparse
import csv
import json
from collections import Counter
from decimal import Decimal


def summarize(stream):
    rows = csv.DictReader(stream)
    required = {'Time [s]', 'Packet ID', 'MOSI', 'MISO'}
    if not rows.fieldnames or not required <= set(rows.fieldnames):
        raise ValueError('expected native SPI CSV with time, packet ID, MOSI and MISO')
    lengths = Counter()
    seen = set()
    current = None
    words = total = 0
    previous = first = packet_start = None
    min_gap = max_gap = None
    for row in rows:
        t = Decimal(row['Time [s]'])
        packet = row['Packet ID'].strip()
        if not t.is_finite() or not packet or (previous is not None and t < previous):
            raise ValueError('invalid time or packet ID')
        if not row['MOSI'].strip() or not row['MISO'].strip():
            raise ValueError('both data directions required')
        if packet != current:
            if packet in seen:
                raise ValueError('packet ID reused noncontiguously')
            if current is not None:
                lengths[words] += 1
                gap = t - packet_start
                min_gap = gap if min_gap is None else min(min_gap, gap)
                max_gap = gap if max_gap is None else max(max_gap, gap)
            else:
                first = t
            seen.add(packet)
            current, words, packet_start = packet, 0, t
        words += 1
        total += 1
        previous = t
    if current is None:
        raise ValueError('empty capture')
    lengths[words] += 1
    return {'packets': len(seen), 'words': total,
            'words_per_packet_histogram': dict(sorted(lengths.items())),
            'capture_span_s': str(previous-first),
            'min_packet_start_interval_s': None if min_gap is None else str(min_gap),
            'max_packet_start_interval_s': None if max_gap is None else str(max_gap),
            'scope': 'capture metadata only; no device identity or protocol validation'}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('csv')
    args = p.parse_args()
    with open(args.csv, encoding='utf-8-sig', newline='') as stream:
        print(json.dumps(summarize(stream), indent=2))
