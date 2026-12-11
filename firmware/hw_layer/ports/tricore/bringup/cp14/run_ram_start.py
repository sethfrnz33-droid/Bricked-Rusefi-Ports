#!/usr/bin/env python3
"""RAM-entry test: no debugger context/stack/PSW initialization."""
import hashlib,json,pathlib,struct,sys,tempfile
from test_irq import Session
root=pathlib.Path(__file__).resolve().parent
elf=root/'ram_start.elf'
qemu=pathlib.Path(sys.argv[1]).resolve()
machine=sys.argv[2]
assert machine in ('tricore_testboard','edc17cp14')
expected=[1234,4095,0xffffffff,0xffffffff,0xffffffff,123456,10000,10,0xffffffff,0xd0000040,0,0x43503134]
with tempfile.TemporaryDirectory(prefix='cp14-ram-') as td:
 s=Session(str(qemu),td,machine,extra=('-kernel',str(elf)) if machine=='tricore_testboard' else ())
 try:
  if machine=='edc17cp14':
   image=elf.read_bytes(); phoff=struct.unpack_from('<I',image,28)[0]; entsize,count=struct.unpack_from('<HH',image,42)
   for i in range(count):
    typ,off,va,pa,filesz,memsz,flags,align=struct.unpack_from('<8I',image,phoff+i*entsize)
    if typ!=1:continue
    assert va==pa and (0xd4000000<=pa<=pa+memsz<=0xd400c000 or 0xd0000000<=pa<=pa+memsz<=0xd000c000)
    payload=image[off:off+filesz]+bytes(memsz-filesz)
    for j in range(0,len(payload),512):
     chunk=payload[j:j+512]; assert s.rsp(f'M{pa+j:x},{len(chunk):x}:'+chunk.hex())=='OK'
   s.reg(36,0xd4000000)
  before=s.regs(); assert before[26]==before[32]==before[33]==before[34]==0 and before[36]==0xd4000000
  # Poison test RAM, proving the guest actually initializes it.
  for j in range(1,129):s.mem(0xd0000000+j*64,[0xa5a5a5a5]*16)
  s.mem(0xd0004000,[0xa5a5a5a5]*12)
  entry=s.until(0xd4000084)
  assert (entry[26],entry[32],entry[33],entry[34])==(0xd0003f00,0xd007e,0xd0001,0)
  assert s.readmem(0xd0004000,12)==(0,)*12
  for i in range(1,129):assert s.readmem(0xd0000000+i*64,16)==tuple([0xd0000+i+1 if i<128 else 0]+[0]*15)
  end=s.until(0xd400007e); actual=list(s.readmem(0xd0004000,12)); assert actual==expected
  report={'machine':machine,'qemu_sha256':hashlib.sha256(qemu.read_bytes()).hexdigest(),'elf_sha256':hashlib.sha256(elf.read_bytes()).hexdigest(),'initial_sp_fcx_lcx_pcxi':[hex(before[i]) for i in (26,33,32,34)],'entry_sp_fcx_lcx_pcxi':[hex(entry[i]) for i in (26,33,32,34)],'entry_bss_zero':True,'csa_frames_verified':128,'expected':expected,'actual':actual,'passed':12,'final_fcx':hex(end[33]),'scope':'synthetic RAM entry; no debugger writes to context registers, PSW or stack pointer; CP14 loader supplies PC only'}
  print(json.dumps(report,indent=2))
 finally:s.close()
