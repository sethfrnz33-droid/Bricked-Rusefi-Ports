"""Bounded offline integer PowerPC ELF runner for the RAM-only E38 diagnostic.
Not a full CPU or hardware simulator; unsupported operations trap. No MMIO.
"""
import struct, subprocess, sys, hashlib
from pathlib import Path
from collections import Counter
MASK=0xffffffff
BASE=0x3f8000
TOP=0x400000

def sx(v,n): return v-(1<<n) if v&(1<<(n-1)) else v

def run(path, bad_data=False, direct_call=False):
    raw=Path(path).read_bytes()
    e=struct.unpack_from('>16sHHIIIIIHHHHHH',raw)
    assert raw[:7]==b'\x7fELF\x01\x02\x01' and e[1:3]==(2,20)
    mem=bytearray([0xa5])*32768; exec_ranges=[]; writes=[]
    for n in range(e[10]):
        kind,off,va,pa,fs,ms,flags,align=struct.unpack_from('>8I',raw,e[5]+n*e[9])
        assert kind==1 and va==pa and BASE<=va<=va+ms<=TOP-4096 and fs<=ms and off+fs<=len(raw)
        mem[va-BASE:va-BASE+fs]=raw[off:off+fs]
        if flags==5: exec_ranges.append((va,va+fs))
        else: assert flags==6
    syms={}
    for line in subprocess.check_output(['readelf','-Ws',str(path)],text=True).splitlines():
        f=line.split()
        if len(f)>=8 and f[0].rstrip(':').isdigit():
            assert f[6]!='UND' or f[0]=='0:'
            syms[f[7]]=int(f[1],16)
    lo,hi=syms['__bss_start'],syms['__bss_end']; bottom=syms['__stack_bottom']
    assert syms['__stack_top']==TOP and bottom==TOP-4096
    assert mem[lo-BASE:hi-BASE]==bytes([0xa5])*(hi-lo)
    if bad_data: struct.pack_into('>I',mem,syms['lab_initialized']-BASE,0)
    r=[0]*32; cr=[False]*32; ca=0; lr=ctr=0; pc=e[4]; count=0; minsp=TOP; hist=Counter(); pcs=set()
    # Direct ABI test starts with an existing caller frame and seeded nonvolatile state.
    if direct_call:
        assert not bad_data
        pc=syms['e38_diag_callable']; lr=syms['_lab_stop']; r[1]=TOP-64; minsp=r[1]
        preserved={i: (0x12340000+i*0x101) for i in (2,*range(13,32))}
        for i,v in preserved.items(): r[i]=v
        cr[8:20]=[True,False,False,False]*3
        saved_cr=cr[8:20].copy(); before=bytes(mem[:bottom-BASE])
    def load(a,n):
        assert BASE<=a<=TOP-n and a%n==0, f'bad read {a:x}/{n}'
        return int.from_bytes(mem[a-BASE:a-BASE+n],'big')
    def store(a,n,v):
        assert a%n==0 and ((not direct_call and lo<=a<=hi-n) or bottom<=a<=TOP-n), f'bad write {a:x}/{n}'
        mem[a-BASE:a-BASE+n]=(v&((1<<(8*n))-1)).to_bytes(n,'big'); writes.append((a,n))
    def compare(field,a,b,signed=False):
        if signed: a,b=sx(a&MASK,32),sx(b&MASK,32)
        cr[field*4:field*4+4]=[a<b,a>b,a==b,False]
    def rot(v,n): return ((v<<n)|(v>>(32-n)))&MASK
    def mask(mb,me):
        return sum(1<<(31-i) for i in range(32) if (mb<=i<=me if mb<=me else i>=mb or i<=me))
    def branch(bo,bi):
        nonlocal ctr
        if not bo&4: ctr=(ctr-1)&MASK
        return (bool(bo&4) or ((ctr!=0)^bool(bo&2))) and (bool(bo&16) or cr[bi]==bool(bo&8))
    while pc!=syms['_lab_stop']:
        assert count<200000 and any(a<=pc<=b-4 for a,b in exec_ranges), f'bad PC {pc:x}'
        w=load(pc,4); op=w>>26; d=(w>>21)&31; a=(w>>16)&31; b=(w>>11)&31; imm=sx(w&65535,16); nxt=pc+4
        count+=1; pcs.add(pc); hist[op]+=1
        if op in (14,15): r[d]=((r[a] if a else 0)+(imm<<(16 if op==15 else 0)))&MASK
        elif op in (12,13):
            x=r[a]+imm; ca=int(x<0 or x>MASK) if imm>=0 else int(r[a]+(imm&MASK)>MASK); r[d]=x&MASK
            if op==13: compare(0,r[d],0,True)
        elif op==7: r[d]=(sx(r[a],32)*imm)&MASK
        elif op==8: x=(imm&MASK)+(~r[a]&MASK)+1; r[d]=x&MASK; ca=int(x>MASK)
        elif op in (10,11): compare(d>>2,r[a],w&65535 if op==10 else imm,op==11)
        elif op in (24,25,26,27,28,29):
            v=(w&65535)<<(16 if op in (25,27,29) else 0)
            r[a]=((r[d]|v) if op in (24,25) else (r[d]^v) if op in (26,27) else (r[d]&v))&MASK
            if op in (28,29): compare(0,r[a],0,True)
        elif op in (20,21):
            m=mask((w>>6)&31,(w>>1)&31); v=rot(r[d],b)&m
            r[a]=(r[a]&~m)|v if op==20 else v
            if w&1: compare(0,r[a],0,True)
        elif op in (32,33,34,35,36,37,38,39):
            addr=((r[a] if a else 0)+imm)&MASK; n=1 if op in (34,35,38,39) else 4
            if op<36: r[d]=load(addr,n)
            else: store(addr,n,r[d])
            if op&1: r[a]=addr
        elif op==18:
            assert not w&2
            if w&1: lr=nxt
            nxt=pc+sx(w&0x3fffffc,26)
        elif op==16:
            assert not w&2 and not w&1
            if branch(d,a): nxt=pc+sx(w&0xfffc,16)
        elif op==19 and (w>>1)&1023==16:
            assert not w&1
            if branch(d,a): nxt=lr&~3
        elif op==31:
            xo=(w>>1)&1023; hist[(op,xo)]+=1
            if xo in (0,32): compare(d>>2,r[a],r[b],xo==0)
            elif xo in (339,467):
                spr=a|(b<<5); assert spr in (8,9)
                if xo==339: r[d]=lr if spr==8 else ctr
                elif spr==8: lr=r[d]
                else: ctr=r[d]
            elif xo==183:
                addr=(r[a]+r[b])&MASK; store(addr,4,r[d]); r[a]=addr
            elif xo in (28,60,124,316,444,24,536,26):
                x,y=r[d],r[b]
                if xo==28: v=x&y
                elif xo==60: v=x&~y
                elif xo==124: v=~(x|y)
                elif xo==316: v=x^y
                elif xo==444: v=x|y
                elif xo==24: v=0 if y&32 else x<<(y&31)
                elif xo==536: v=0 if y&32 else x>>(y&31)
                else: v=32-x.bit_length()
                r[a]=v&MASK
                if w&1: compare(0,r[a],0,True)
            elif xo in (8,10,40,136,138,202,235,266,11,459):
                x,y=r[a],r[b]
                if xo==8: v=y+(~x&MASK)+1; ca=int(v>MASK)
                elif xo==10: v=x+y; ca=int(v>MASK)
                elif xo==40: v=y-x
                elif xo==136: v=y+(~x&MASK)+ca; ca=int(v>MASK)
                elif xo==138: v=x+y+ca; ca=int(v>MASK)
                elif xo==202: v=x+ca; ca=int(v>MASK)
                elif xo==235: v=x*y
                elif xo==266: v=x+y
                elif xo==11: v=(x*y)>>32
                else: assert y; v=x//y
                r[d]=v&MASK
                if w&1: compare(0,r[d],0,True)
            else: raise AssertionError(f'unknown xo {xo} at {pc:x}: {w:x}')
        else: raise AssertionError(f'unknown op {op} at {pc:x}: {w:x}')
        pc=nxt; minsp=min(minsp,r[1])
    if direct_call:
        assert r[3]==31 and r[1]==TOP-64 and lr==syms['_lab_stop']
        assert all(r[i]==v for i,v in preserved.items()) and cr[8:20]==saved_cr
        assert bytes(mem[:bottom-BASE])==before
        assert minsp>=bottom and minsp%16==0
        return dict(result=r[3],instructions=count,unique_pcs=len(pcs),stack_bytes=TOP-64-minsp,stores=len(writes),preserved_gprs=len(preserved),preserved_cr_fields=3,sha256=hashlib.sha256(raw).hexdigest())
    result=load(syms['lab_result'],4)
    assert result==(62 if bad_data else 63),f'result {result:x}'
    assert r[1]==TOP-16 and minsp>=bottom and minsp%16==0
    assert mem[hi-BASE:bottom-BASE]==bytes([0xa5])*(bottom-hi)
    assert all(load(syms['lab_zero']+i*4,4)==0 for i in range(4))
    return dict(result=result,instructions=count,unique_pcs=len(pcs),stack_bytes=TOP-minsp,stores=len(writes),sha256=hashlib.sha256(raw).hexdigest())

if __name__=='__main__':
    import json
    results={'positive':run(sys.argv[1]),'negative_data':run(sys.argv[1],True)}
    if '--callable' in sys.argv[2:]: results['direct_call']=run(sys.argv[1],direct_call=True)
    print(json.dumps(results,indent=2))
