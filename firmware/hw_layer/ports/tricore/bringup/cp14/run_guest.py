#!/usr/bin/env python3
import hashlib, json, pathlib, struct, sys, tempfile
from handoff.test_irq import Session

root = pathlib.Path(__file__).resolve().parent
elf = root / 'guest.elf'
expected = [1234,4095,0xffffffff,0xffffffff,0xffffffff,123456,10000,10,0xffffffff,0xd0000040,0,0x43503134]
qemu = pathlib.Path(sys.argv[1]).resolve()
machine = sys.argv[2] if len(sys.argv)>2 else 'tricore_testboard'
assert machine in ('tricore_testboard','edc17cp14')
with tempfile.TemporaryDirectory(prefix='cp14-native-') as td:
    s = Session(str(qemu),td,machine,extra=('-kernel',str(elf)) if machine=='tricore_testboard' else ())
    try:
        if machine=='edc17cp14':
            image=elf.read_bytes()
            phoff=struct.unpack_from('<I',image,28)[0]
            entsize,count=struct.unpack_from('<HH',image,42)
            for i in range(count):
                typ,off,va,pa,filesz,memsz,flags,align=struct.unpack_from('<8I',image,phoff+i*entsize)
                if typ!=1: continue
                assert va==pa and (0xd4000000<=pa<=pa+memsz<=0xd400c000 or 0xd0000000<=pa<=pa+memsz<=0xd000c000)
                payload=image[off:off+filesz]+bytes(memsz-filesz)
                for j in range(0,len(payload),512):
                    chunk=payload[j:j+512]
                    assert s.rsp(f'M{pa+j:x},{len(chunk):x}:'+chunk.hex())=='OK'
        # Synthetic CPU-test fixture, not the ECU's reset/boot sequence.
        for i in range(1,129):
            s.mem(0xd0000000+i*64,[0xd0000+i+1 if i<128 else 0]+[0]*15)
        for n,v in {26:0xd0003f00,32:0xd0080,33:0xd0001,34:0,35:0x80000980,36:0xd4000006}.items():
            s.reg(n,v)
        s.mem(0xd0004000,[0xa5a5a5a5]*12)
        r=s.until(0xd4000000)
        actual=list(s.readmem(0xd0004000,12))
        report={'qemu_sha256':hashlib.sha256(qemu.read_bytes()).hexdigest(),'elf_sha256':hashlib.sha256(elf.read_bytes()).hexdigest(),'expected':expected,'actual':actual,'passed':sum(a==b for a,b in zip(actual,expected)),'checks':len(expected),'pc':hex(r[36]),'fcx':hex(r[33]),'machine':machine,'scope':'synthetic RAM guest, debugger-initialized context and stack, no physical MMIO or OEM firmware'}
        print(json.dumps(report,indent=2)); assert actual==expected
    finally:
        s.close()
