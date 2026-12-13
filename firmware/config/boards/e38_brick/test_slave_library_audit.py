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

    def test_os_packaging_evidence(self):
        prefix = bytes(range(96))
        for tail in (bytes(32), bytes(range(32))):
            other = bytes(x ^ 255 for x in tail)
            data = prefix + tail + prefix + other
            r = inspect_segment(data, 12345678, 'slave-os')
            self.assertTrue(r['observed_packaging_pattern'])
            self.assertEqual(r['header_pair_matching_bytes'], 96)
            self.assertFalse(r['full_slave_flash'])
            for pos in (0, 95, 96, 127):
                altered = bytearray(data)
                altered[128 + pos] = altered[pos] if pos >= 96 else altered[pos] ^ 1
                self.assertFalse(inspect_segment(altered, 12345678, 'slave-os')['observed_packaging_pattern'])
        self.assertFalse(inspect_segment(bytes(256), 1, 'slave-os')['observed_packaging_pattern'])

    def test_invalid_target(self):
        with self.assertRaises(ValueError):
            inspect_segment(b'', 1, 'main')


if __name__ == '__main__':
    unittest.main()
