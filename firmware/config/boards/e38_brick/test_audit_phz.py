import hashlib
import json
import tempfile
import unittest
import zipfile
from pathlib import Path
from audit_phz import audit, SIZE

class TestPackage(unittest.TestCase):
    def test_cases(self):
        data = bytes(range(256)) * (SIZE // 256)
        with tempfile.TemporaryDirectory() as td:
            p = Path(td) / 'test.phz'
            for mode in ('valid', 'bad_hash', 'bad_size', 'missing_main', 'truncated', 'uniform', 'duplicate_target', 'unsafe_name', 'wrong_type', 'wrong_version'):
                d = data[:-1] if mode == 'truncated' else bytes(SIZE) if mode == 'uniform' else data
                main = {'target':'main','file':'main.bin','size':len(d), 'sha256':hashlib.sha256(d).hexdigest(),'osid':1}
                if mode == 'bad_hash': main['sha256'] = '0' * 64
                if mode == 'bad_size': main['size'] -= 1
                if mode == 'unsafe_name': main['file'] = '../main.bin'
                images = [main, {'target':'slave-os','file':'2.bin','partNumber':2}]
                if mode == 'duplicate_target': images.append(main.copy())
                m = {'format':'pcmhammer/package','formatVersion':2 if mode=='wrong_version' else 1,'controllers':[{'id':1,'moduleType':'E67' if mode=='wrong_type' else 'E38','images':images}]}
                with zipfile.ZipFile(p,'w',compression=zipfile.ZIP_DEFLATED) as z:
                    z.writestr('manifest.json',json.dumps(m))
                    if mode != 'missing_main': z.writestr('1/main.bin',d)
                original = p.read_bytes()
                if mode in ('duplicate_target','unsafe_name','wrong_type','wrong_version'):
                    with self.assertRaises(ValueError): audit(p)
                else:
                    r = audit(p)
                    self.assertEqual(r['main_integrity_passed'],mode=='valid')
                    self.assertFalse(r['flash_ready'])
                    self.assertFalse(r['independent_read_verified'])
                    self.assertFalse(r['images'][1]['present'])
                self.assertEqual(p.read_bytes(),original)
if __name__ == '__main__': unittest.main()
