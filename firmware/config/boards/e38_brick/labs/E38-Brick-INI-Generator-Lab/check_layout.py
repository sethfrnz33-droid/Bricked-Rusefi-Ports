from pathlib import Path
import re,sys
p=Path(sys.argv[1]); s=p.read_text(encoding='cp1252')
out=['#include <cstdint>','#include <cstddef>','#include <cstdio>','#include "rusefi_generated_e38_brick_lab.h"','#include "engine_configuration_generated_structures_e38_brick_lab.h"']; count=0; bits=[]
for st, body in re.findall(r'^struct (\w+) \{\n(.*?)^\};',s,re.M|re.S):
 for comment, decl in re.findall(r'/\*\*(.*?)\*/\s*([^;]+);',body,re.S):
  m=re.search(r'\boffset (\d+)(?: bit (\d+))?',comment)
  if not m: continue
  if m[2] is not None:
   name=re.search(r'\b(\w+)\s*:\s*1\s*\{\s*\}\s*$',decl.strip())
   if not name: raise ValueError((st,decl))
   bits.append((st,name[1],int(m[1]),int(m[2])));continue
  name=re.search(r'\b(\w+)\s*(?:\[[^]]+\]\s*)*(?:=\s*\{[^}]*\})?\s*$',decl.strip())
  if not name: raise ValueError((st,decl))
  out.append(f'static_assert(offsetof({st}, {name[1]}) == {m[1]}, "{st}.{name[1]}");');count+=1
out.append('int main() {')
out.append('  static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__, "host test requires little endian");')
for st,name,offset,bit in bits:
 out.append(f'  {{ {st} v{{}}; auto *p = reinterpret_cast<unsigned char*>(&v); for (size_t i=0;i<sizeof(v);++i) p[i]=0; v.{name}=true; for(size_t i=0;i<sizeof(v);++i) if(p[i] != (i=={offset+bit//8} ? {1<<(bit%8)} : 0)) {{ std::puts("{st}.{name} mismatch"); return 1; }} }}')
out.append(f'  std::puts("PASS {count} field offsets and {len(bits)} little-endian host bitfield storage checks"); return 0; }}')
Path(sys.argv[2]).write_text('\n'.join(out)+'\n');print(f'offset assertions: {count}; host bitfield checks: {len(bits)}')
