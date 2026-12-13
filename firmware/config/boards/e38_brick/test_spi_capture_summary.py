import io
import unittest
from spi_capture_summary import summarize

HEADER = 'Time [s],Packet ID,MOSI,MISO\n'

class CaptureTests(unittest.TestCase):
    def test_packet_lengths(self):
        r = summarize(io.StringIO(HEADER+'0,0,0x00,0x01\n0.001,0,0x02,0x03\n0.010,1,0x04,0x05\n0.030,2,0x06,0x07\n'))
        self.assertEqual(r['packets'], 3)
        self.assertEqual(r['words'], 4)
        self.assertEqual(r['words_per_packet_histogram'], {1:2,2:1})
        self.assertEqual(r['min_packet_start_interval_s'], '0.010')
        self.assertEqual(r['max_packet_start_interval_s'], '0.020')
        self.assertEqual(r['capture_span_s'], '0.030')
    def test_single(self):
        r = summarize(io.StringIO(HEADER+'-1,4,0x00,0x00\n'))
        self.assertIsNone(r['min_packet_start_interval_s'])
        self.assertEqual(r['packets'], 1)
    def test_invalid(self):
        for text in ['', HEADER, HEADER+'NaN,0,0,0\n', HEADER+'0,,0,0\n', HEADER+'0,0,,0\n', HEADER+'1,0,0,0\n0,1,0,0\n', HEADER+'0,0,0,0\n1,1,0,0\n2,0,0,0\n']:
            with self.subTest(text=text), self.assertRaises(ValueError):
                summarize(io.StringIO(text))

if __name__ == '__main__': unittest.main()
