"""Offline QSPI clock configuration candidates; no payloads, hardware or device inference."""
import argparse
from collections import Counter
import hashlib
import json
import struct
import zipfile


def decode_clock(value):
    bits = (value >> 10) & 15
    divisor = value & 255
    return (bool(value & 0x8000), bool(value & 0x4000),
            (value >> 8) & 3, 16 if bits == 0 else max(8, bits),
            2 * divisor if divisor >= 2 else 0, 0 < bits < 8)


def scan(data, window=32):
    if not 1 <= window <= 64:
        raise ValueError('window must be 1..64')
    words = [x[0] for x in struct.iter_unpack('>I', data[:len(data)//4*4])]
    hits = {}
    for start, seed in enumerate(words):
        if seed >> 26 != 15 or (seed >> 16) & 31 or seed & 65535 != 0x30:
            continue
        known = {}
        for index in range(start, min(start+window, len(words))):
            w = words[index]; op = w >> 26; d = (w >> 21) & 31; a = (w >> 16) & 31
            imm = w & 65535; signed = imm - 65536 if imm & 32768 else imm
            base = 0 if a == 0 else known.get(a)
            if op in (14, 15):
                if base is None: known.pop(d, None)
                else: known[d] = (base + (signed << (16 if op == 15 else 0))) & 0xffffffff
            elif op in (24, 25):
                src = known.get(d)
                if src is None: known.pop(a, None)
                else: known[a] = src | (imm << (16 if op == 25 else 0))
            elif op in (32,34,40,42):
                known.pop(d,None)
            elif op in (36,38,44):
                if op == 44 and base is not None and (base+signed)&0xffffffff == 0x305018:
                    value = known.get(d)
                    key = index
                    if value is not None:
                        hits.setdefault(key,set()).add(value & 65535)
                    else:
                        hits.setdefault(key,set())
            elif op in (10,11): pass
            else: break
            if not known: break
    groups = Counter(decode_clock(next(iter(v))) for v in hits.values() if len(v)==1)
    return {'candidate_sites':len(hits), 'unknown_or_conflicting':sum(len(v)!=1 for v in hits.values()),
            'configurations':[dict(master=k[0], open_drain=k[1], spi_mode=k[2], configured_bits=k[3],
                system_clock_divisor=k[4], reserved_width_field=k[5], candidate_sites=n)
                for k,n in sorted(groups.items())]}


def audit(path):
    with zipfile.ZipFile(path) as z:
        if len(z.namelist()) != len(set(z.namelist())) or z.getinfo('manifest.json').file_size > 65536:
            raise ValueError('invalid manifest archive')
        m=json.loads(z.read('manifest.json'))
        c,=m['controllers']
        if m.get('format')!='pcmhammer/package' or m.get('formatVersion')!=1 or c['moduleType']!='E38':
            raise ValueError('unsupported package')
        i,=[i for i in c['images'] if i['target']=='main']
        name=f"{c['id']}/{i['file']}"
        if z.getinfo(name).file_size!=2097152: raise ValueError('invalid image size')
        data=z.read(name); digest=hashlib.sha256(data).hexdigest()
        if i['sha256']!=digest or i['size']!=len(data): raise ValueError('invalid image integrity')
        return dict(osid=i['osid'],sha256=digest,scan=scan(data),scope='static candidates; no live mode, chip select, absolute clock, or protocol verified')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('package');a=p.parse_args()
    print(json.dumps(audit(a.package),indent=2))
