import io
import unittest
from spi_identity_evidence import inspect_capture

PARTS = {'slave_os': 12345678, 'slave_calibration': 87654321}
HEADER = 'Time [s],Packet ID,MOSI,MISO\n'


def capture(packets, bits):
    lines = [HEADER]
    n = 0
    for index, packet in enumerate(packets):
        for pos in range(0, len(packet), bits // 8):
            v = int.from_bytes(packet[pos:pos+bits//8], 'big')
            lines.append(f'{n},{index},0x0,0x{v:x}\n')
            n += 1
    return io.StringIO(''.join(lines))


class IdentityTests(unittest.TestCase):
    def test_matching(self):
        for bits in (8, 16):
            for part in PARTS.values():
                for fmt in ('ascii', 'be32'):
                    data = str(part).encode() if fmt == 'ascii' else part.to_bytes(4, 'big')
                    r = inspect_capture(capture([data, data+data, b'\0\0'], bits), bits, PARTS)
                    for name, value in PARTS.items():
                        for form in ('ascii', 'be32'):
                            self.assertEqual(r['parts'][name][form+'_packets'], 2 if value == part and form == fmt else 0)
                    self.assertFalse(r['companion_compatibility_verified'])
                    self.assertFalse(r['flash_ready'])

    def test_no_cross_packet(self):
        for bits in (8,16):
            data = PARTS['slave_os'].to_bytes(4, 'big')
            r = inspect_capture(capture([data[:2], data[2:]], bits), bits, PARTS)
            self.assertEqual(r['parts']['slave_os']['be32_packets'], 0)

    def test_mosi_ignored(self):
        data = PARTS['slave_os'].to_bytes(4, 'big')
        s = HEADER + ''.join(f'{i},0,0x{v:x},0x00\n' for i,v in enumerate(data))
        self.assertEqual(inspect_capture(io.StringIO(s),8,PARTS)['parts']['slave_os']['be32_packets'],0)

    def test_bad_records(self):
        for s in ('', HEADER, HEADER+'0,0,0x1,0x100\n', HEADER+'0,0,0x0,12\n', HEADER+'NaN,0,0x0,0x0\n', HEADER+'1,0,0x0,0x0\n0,1,0x0,0x0\n', HEADER+'0,0,0x0,0x0\n1,1,0x0,0x0\n2,0,0x0,0x0\n'):
            with self.subTest(s=s), self.assertRaises(ValueError):
                inspect_capture(io.StringIO(s),8,PARTS)

    def test_width(self):
        with self.assertRaises(ValueError):
            inspect_capture(capture([b'\0'],8), 12, PARTS)

    def test_part(self):
        with self.assertRaises(ValueError):
            inspect_capture(capture([b'\0'],8),8,{'bad':0})

if __name__ == '__main__':
    unittest.main()
