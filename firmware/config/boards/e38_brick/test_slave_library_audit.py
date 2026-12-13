import json
from pathlib import Path
import tempfile
import unittest
import zipfile
from slave_library_audit import audit, inspect_segment, SIZES


def fixture(part, size):
    prefix = str(part).encode() + part.to_bytes(4, 'big')
    return prefix + bytes(size - len(prefix))


class TestAudit(unittest.TestCase):
    def test_segment(self):
        for target, size in SIZES.items():
            data = fixture(12345678, size)
            self.assertTrue(inspect_segment(data, 12345678, target)['identity_candidate'])
            self.assertFalse(inspect_segment(data, 12345679, target)['identity_candidate'])
            self.assertFalse(inspect_segment(data[:-1], 12345678, target)['identity_candidate'])
            self.assertFalse(inspect_segment(bytes(size), 12345678, target)['identity_candidate'])

    def test_package(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td); package = root / 'test.phz'
            images = [dict(target=t, partNumber=i, file=f'{i}.bin') for i, t in enumerate(SIZES, 1)]
            manifest = dict(format='pcmhammer/package', formatVersion=1, controllers=[dict(moduleType='E38', images=images)])
            with zipfile.ZipFile(package, 'w') as z:
                z.writestr('manifest.json', json.dumps(manifest))
            self.assertFalse(audit(package, root)['both_identity_candidates'])
            for i, t in enumerate(SIZES, 1):
                (root / f'{i}.bin').write_bytes(fixture(i, SIZES[t]))
            result = audit(package, root)
            self.assertTrue(result['both_identity_candidates'])
            self.assertFalse(result['compatibility_verified'])
            self.assertFalse(result['flash_ready'])
            (root / '2.bin').write_bytes(fixture(3, SIZES['slave-calibration']))
            self.assertFalse(audit(package, root)['both_identity_candidates'])

    def test_invalid_target(self):
        with self.assertRaises(ValueError):
            inspect_segment(b'', 1, 'main')


if __name__ == '__main__':
    unittest.main()
