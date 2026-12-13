import tempfile
import unittest
from pathlib import Path
from audit_read import audit, SIZE

class AuditTests(unittest.TestCase):
    def test_comparison(self):
        with tempfile.TemporaryDirectory() as root:
            a, b = Path(root)/'a.bin', Path(root)/'b.bin'
            sample = bytes(range(256)) * (SIZE//256)
            for x, y, passed in [(sample,sample,True), (sample,sample[:-1]+b'\x00',False),
                                 (sample[:-1],sample[:-1],False), (b'\xff'*SIZE,b'\xff'*SIZE,False),
                                 (b'',b'',False)]:
                a.write_bytes(x); b.write_bytes(y)
                r = audit(a,b)
                self.assertEqual(r['backup_comparison_passed'],passed)
                self.assertFalse(r['flash_ready'])
                self.assertEqual(a.read_bytes(),x)
                self.assertEqual(b.read_bytes(),y)
            with self.assertRaises(ValueError): audit(a,a)
            with self.assertRaises(OSError): audit(a,Path(root)/'missing')

if __name__ == '__main__': unittest.main()
