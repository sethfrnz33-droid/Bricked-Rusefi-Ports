"""Offline integer frame instruction-subset verifier, not a CPU exception model."""
import random, struct, subprocess, sys
from pathlib import Path
p=Path(sys.argv[1]); raw=p.read_bytes()
e=struct.unpack_from('>16sHHIIIIIHHHHHH',raw)
assert raw[:7]==b'\x7fELF\x01\x02\x01' and e[2]==20
sections=[struct.unpack_from('>10I',raw,e[6]+n*e[11]) for n in range(e[12])]
strings=sections[e[13]]; names=raw[strings[4]:strings[4]+strings[5]]
s=next(s for s in sections if names[s[0]:].split(b'\0',1)[0]==b'.text.exception_lab')
code=raw[s[4]:s[4]+s[5]]; base=s[3]
syms={}
for line in subprocess.check_output(['readelf','-Ws',str(p)],text=True).splitlines():
    f=line.split()
    if len(f)>=8 and f[0].rstrip(':').isdigit(): syms[f[7]]=int(f[1],16)
R=random.Random(561); total=0
for case in range(1024):
    regs=[R.getrandbits(32) for _ in range(32)]; regs[1]=0x400000-(case%16)*16
    orig=regs[:]; special={n:R.getrandbits(32) for n in (1,8,9,26,27)}; cr=R.getrandbits(32)
    saved=special.copy(); savedcr=cr; frame=orig[1]-176; mem=bytearray([0xa5])*4096; start=0x3ff000
    def put(addr,val):
        assert frame<=addr<=frame+172 and addr%4==0
        struct.pack_into('>I',mem,addr-start,val)
    def get(addr):
        assert frame<=addr<=frame+172 and addr%4==0
        return struct.unpack_from('>I',mem,addr-start)[0]
    def run(pc,stop):
        global cr,total
        while pc!=stop:
            assert base<=pc<base+len(code) and pc%4==0
            w=struct.unpack_from('>I',code,pc-base)[0]; total+=1; pc+=4
            op=w>>26; d=(w>>21)&31; a=(w>>16)&31; imm=w&65535; imm-=65536 if imm&32768 else 0
            if op in (32,36,37,46,47):
                addr=(regs[a] if a else 0)+imm
                if op==32: regs[d]=get(addr)
                elif op in (36,37):
                    put(addr,regs[d])
                    if op==37: regs[a]=addr
                else:
                    for k in range(d,32):
                        if op==46: regs[k]=get(addr+4*(k-d))
                        else: put(addr+4*(k-d),regs[k])
            elif op==31:
                xo=(w>>1)&1023; spr=((w>>16)&31)|(((w>>11)&31)<<5)
                if xo==19: regs[d]=cr
                elif xo==144 and ((w>>12)&255)==255: cr=regs[d]
                elif xo==339: regs[d]=special[spr]
                elif xo==467: special[spr]=regs[d]
                else: raise AssertionError(hex(w))
            elif w==0x4c000064:
                assert stop is None
                return  # rfi boundary: no MSR/PC semantics simulated
            else: raise AssertionError(hex(w))
    run(syms['mpc5xx_lab_capture'],syms['mpc5xx_lab_captured'])
    assert regs[1]==frame and get(frame)==orig[1]
    assert [get(frame+8+4*k) for k in range(32)]==orig
    assert [get(frame+x) for x in (136,140,144,148,152,156)]==[savedcr,saved[8],saved[9],saved[1],saved[26],saved[27]]
    assert mem[:frame-start]==bytes([0xa5])*(frame-start)
    assert mem[frame-start+160:]==bytes([0xa5])*(4096-(frame-start+160))
    regs[:]=[R.getrandbits(32) for _ in range(32)]; regs[1]=frame
    special={n:R.getrandbits(32) for n in special}; cr=R.getrandbits(32)
    run(syms['mpc5xx_lab_resume'],None)
    assert regs==orig and special==saved and cr==savedcr
print(f'1024 frame round trips passed; {total} decoded instructions; rfi boundary only')
