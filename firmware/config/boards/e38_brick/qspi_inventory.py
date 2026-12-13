"""Read-only aggregate QSMCM access inventory for an E38 PHZ main image.
Not a protocol decoder: raw data can look like PPC instructions. No hardware IO.
"""
import argparse
from collections import Counter
import hashlib
import json
import struct
import zipfile

ACCESS = {32: ('read',4), 34: ('read',1), 36: ('write',4), 38: ('write',1),
          40: ('read',2), 42: ('read',2), 44: ('write',2)}

def scan(data, window=32):
    if not 1 <= window <= 64:
        raise ValueError('window must be 1..64')
    words = [x[0] for x in struct.iter_unpack('>I', data[:len(data)//4*4])]
    hits = set()
    for start, seed in enumerate(words):
        if seed >> 26 != 15 or (seed >> 16)&31 or seed & 65535 != 0x30:
            continue
        known = {}
        for index in range(start, min(start+window, len(words))):
            w = words[index]; op=w>>26; d=(w>>21)&31; a=(w>>16)&31; imm=w&65535
            signed=imm-65536 if imm&32768 else imm
            base=0 if a==0 else known.get(a)
            if op in (14,15):
                if base is None: known.pop(d,None)
                else: known[d]=(base+(signed<<(16 if op==15 else 0)))&0xffffffff
            elif op in (24,25):
                src=known.get(d)
                if src is None: known.pop(a,None)
                else: known[a]=src|(imm<<(16 if op==25 else 0))
            elif op in ACCESS:
                kind,width=ACCESS[op]
                if base is not None:
                    addr=(base+signed)&0xffffffff
                    # Main QSMCM window only. No assumption about chip-select routing.
                    if 0x305000<=addr and addr+width<=0x305400:
                        off=addr-0x305000
                        group=('control/status' if 0x18<=off and off+width<=0x20 else
                               'receive RAM' if 0x140<=off and off+width<=0x180 else
                               'transmit RAM' if 0x180<=off and off+width<=0x1c0 else
                               'command RAM' if 0x1c0<=off and off+width<=0x1e0 else 'other QSMCM')
                        hits.add((index,addr,kind,width,group))
                if kind=='read': known.pop(d,None)
            elif op in (10,11): pass
            else: break
            if not known: break
    counts=Counter((h[4],h[2]) for h in hits)
    return {'candidate_count':len(hits), 'groups':{g:{k:counts[g,k] for k in ('read','write')} for g in sorted({h[4] for h in hits})}}

def audit(path):
    with zipfile.ZipFile(path) as z:
        if z.getinfo('manifest.json').file_size>65536: raise ValueError('manifest too large')
        m=json.loads(z.read('manifest.json'))
        if m.get('format')!='pcmhammer/package' or m.get('formatVersion')!=1: raise ValueError('unknown package')
        c,=m['controllers']
        if c['moduleType']!='E38': raise ValueError('not E38')
        main,=[i for i in c['images'] if i['target']=='main']
        name=f"{c['id']}/{main['file']}"
        if z.getinfo(name).file_size!=2097152: raise ValueError('unexpected main size')
        data=z.read(name)
        digest=hashlib.sha256(data).hexdigest()
        if main['sha256']!=digest or main['size']!=len(data): raise ValueError('main integrity mismatch')
        return {'osid':main['osid'],'sha256':digest,'bytes':len(data),'slave_images':[{ 'target':i['target'],'part_number':i.get('partNumber'),'present':f"{c['id']}/{i['file']}" in z.namelist()} for i in c['images'] if i['target']!='main'], 'scan':scan(data), 'scope':'static direct-address candidates only; no execution, chip-select identification or protocol confirmation'}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('package');a=p.parse_args()
    print(json.dumps(audit(a.package),indent=2))
