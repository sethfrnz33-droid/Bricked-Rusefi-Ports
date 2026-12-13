"""Check ELF layout and execute only the linked startup's integer subset.
Does not execute the C++ payload or model the MPC561 peripherals.
"""
import struct, sys, subprocess
from pathlib import Path
p=Path(sys.argv[1]); raw=p.read_bytes()
assert raw[:7]==b'\x7fELF\x01\x02\x01'
e=struct.unpack_from('>16sHHIIIIIHHHHHH',raw)
assert e[1:3]==(2,20) and e[4]==0x3f8000
base=0x3f8000; top=0x400000; bottom=top-4096
ram=bytearray([0xa5])*32768
for n in range(e[10]):
    kind,off,va,pa,fs,ms,flags,align=struct.unpack_from('>8I',raw,e[5]+n*e[9])
    assert kind==1 and va==pa and base<=va<=va+ms<=bottom and fs<=ms and off+fs<=len(raw)
    assert flags in (5,6)
    ram[va-base:va-base+fs]=raw[off:off+fs]
syms={}
for line in subprocess.check_output(['readelf','-Ws',str(p)],text=True).splitlines():
    f=line.split()
    if len(f)>=8 and f[0].rstrip(':').isdigit():
        assert f[6]!='UND' or f[0]=='0:'
        syms[f[7]]=int(f[1],16)
assert syms['__stack_top']==top and syms['__stack_bottom']==bottom
lo,hi=syms['__bss_start'],syms['__bss_end']; assert base<lo<=hi<=bottom
assert ram[lo-base:hi-base]==bytes([0xa5])*(hi-lo)
r=[0]*32; pc=e[4]; lt=False; lr=0; count=0
sx=lambda n,b: n-(1<<b) if n&(1<<(b-1)) else n
while pc!=syms['e38_lab_main']:
    assert count<10000 and base<=pc<lo and pc%4==0
    ins=struct.unpack_from('>I',ram,pc-base)[0]; count+=1
    op=ins>>26; d=(ins>>21)&31; a=(ins>>16)&31; b=(ins>>11)&31; imm=sx(ins&65535,16); nxt=pc+4
    if op in (14,15): r[d]=((r[a] if a else 0)+(imm<<(16 if op==15 else 0)))&0xffffffff
    elif op==37:
        ea=r[a]+imm; assert bottom<=ea<=top-4
        struct.pack_into('>I',ram,ea-base,r[d]); r[a]=ea
    elif op==31 and ins&0x7ff==64: lt=r[a]<r[b]
    elif op==16 and d==4 and a==0:
        if not lt: nxt=pc+sx(ins&0xfffc,16)
    elif op==38:
        ea=r[a]+imm; assert lo<=ea<hi; ram[ea-base]=r[d]&255
    elif op==18 and not ins&2:
        if ins&1: lr=pc+4
        nxt=pc+sx(ins&0x3fffffc,26)
    else: raise AssertionError(hex(ins))
    pc=nxt
assert r[1]==top-16 and lr==syms['_lab_stop']
assert ram[lo-base:hi-base]==bytes(hi-lo)
assert ram[lo-base-1]==0xa5 and ram[hi-base]==0xa5
assert struct.unpack_from('>I',ram,syms['lab_initialized']-base)[0]==0x45333833
assert struct.unpack_from('>I',ram,r[1]-base)[0]==0
print(f'ELF and {count} startup instructions verified; {hi-lo} poisoned BSS bytes cleared; stack aligned; initialized data preserved')
