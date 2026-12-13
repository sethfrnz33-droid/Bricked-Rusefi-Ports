import struct
import unittest
from qspi_clock_inventory import decode_clock, scan

def ins(op,d,a,imm): return op<<26 | d<<21 | a<<16 | (imm&65535)
def code(*words): return struct.pack('>'+str(len(words))+'I',*words)

class ClockTests(unittest.TestCase):
    def test_all_fields(self):
        for v in range(65536):
            master,drain,mode,bits,div,reserved=decode_clock(v)
            self.assertEqual((master,drain,mode),(bool(v&32768),bool(v&16384), (2 if v&512 else 0)+(1 if v&256 else 0)))
            width=(v//1024)%16
            self.assertEqual(bits,16 if width==0 else max(8,width))
            self.assertEqual(reserved,1<=width<=7)
            self.assertEqual(div,0 if v%256<2 else 2*(v%256))
    def test_known(self):
        r=scan(code(ins(15,3,0,0x30),ins(14,4,0,0x8004),ins(44,4,3,0x5018)))
        self.assertEqual(r['candidate_sites'],1)
        self.assertEqual(r['configurations'],[dict(master=True,open_drain=False,spi_mode=0,configured_bits=16,system_clock_divisor=8,reserved_width_field=False,candidate_sites=1)])
    def test_unknown(self):
        r=scan(code(ins(15,3,0,0x30),ins(44,4,3,0x5018)))
        self.assertEqual(r['unknown_or_conflicting'],1)
    def test_clobber(self):
        r=scan(code(ins(15,3,0,0x30),ins(14,4,0,0x8004),ins(40,4,3,0x501a),ins(44,4,3,0x5018)))
        self.assertEqual(r['unknown_or_conflicting'],1)
    def test_ignore_other_register(self):
        self.assertEqual(scan(code(ins(15,3,0,0x30),ins(44,4,3,0x501a)))['candidate_sites'],0)
    def test_stop_branch(self):
        self.assertEqual(scan(code(ins(15,3,0,0x30),0x48000004,ins(44,4,3,0x5018)))['candidate_sites'],0)
    def test_window(self):
        for w in (0,65):
            with self.assertRaises(ValueError): scan(b'',w)

if __name__=='__main__': unittest.main()
