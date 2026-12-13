import struct
import unittest
from qspi_inventory import scan

def code(*words): return struct.pack('>'+str(len(words))+'I',*words)
def ins(op,d,a,imm): return op<<26 | d<<21 | a<<16 | (imm&65535)

class TestInventory(unittest.TestCase):
    def test_regions(self):
        for off,g in [(0x18,'control/status'),(0x140,'receive RAM'),(0x180,'transmit RAM'),(0x1c0,'command RAM'),(0x10,'other QSMCM')]:
            with self.subTest(off=off):
                r=scan(code(ins(15,3,0,0x30),ins(14,3,3,0x5000),ins(40,4,3,off),ins(44,4,3,off)))
                self.assertEqual(r,{'candidate_count':2,'groups':{g:{'read':1,'write':1}}})
    def test_stop_at_branch(self):
        self.assertEqual(scan(code(ins(15,3,0,0x30),0x48000004,ins(40,4,3,0x5018)))['candidate_count'],0)
    def test_clobber(self):
        self.assertEqual(scan(code(ins(15,3,0,0x30),ins(40,3,3,0x5018),ins(40,4,3,0x5018)))['candidate_count'],1)
    def test_non_qspi(self):
        self.assertEqual(scan(code(ins(15,3,0,0x30),ins(40,4,3,0x6000)))['candidate_count'],0)
    def test_duplicate_seed(self):
        self.assertEqual(scan(code(ins(15,3,0,0x30),ins(15,3,0,0x30),ins(40,4,3,0x5018)))['candidate_count'],1)
    def test_boundary(self):
        self.assertEqual(scan(code(ins(15,3,0,0x30),ins(32,4,3,0x53fe)))['candidate_count'],0)
    def test_window(self):
        with self.assertRaises(ValueError): scan(b'',0)
        with self.assertRaises(ValueError): scan(b'',65)
        self.assertEqual(scan(code(ins(15,3,0,0x30),ins(40,4,3,0x5018)),1)['candidate_count'],0)
if __name__=='__main__': unittest.main()
