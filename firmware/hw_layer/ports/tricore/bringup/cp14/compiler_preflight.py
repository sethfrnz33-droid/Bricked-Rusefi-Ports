#!/usr/bin/env python3
"""Compile an ordinary freestanding TriCore object; no ECU or flash access."""
import argparse
import pathlib
import shutil
import struct
import subprocess
import tempfile


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--prefix', default='tricore-elf-')
    args = p.parse_args()
    for tool in ('gcc', 'g++', 'readelf', 'objdump'):
        if not shutil.which(args.prefix + tool):
            p.exit(2, f'Missing target tool: {args.prefix}{tool}\n')
    compiler = args.prefix + 'g++'
    target = subprocess.check_output([compiler, '-dumpmachine'], text=True).strip()
    if not target.startswith('tricore'):
        p.exit(3, f'Unexpected target: {target}\n')
    with tempfile.TemporaryDirectory() as tmp:
        root = pathlib.Path(tmp)
        src, obj = root / 'probe.cpp', root / 'probe.o'
        src.write_text('extern "C" unsigned probe(unsigned a, unsigned b) { return a + b; }\n')
        subprocess.run([compiler, '-mtc13', '-std=c++17', '-ffreestanding',
                        '-fno-exceptions', '-fno-rtti', '-c', str(src), '-o', str(obj)], check=True)
        b = obj.read_bytes()
        if len(b) < 52 or b[:6] != b'\x7fELF\x01\x01' or struct.unpack_from('<HH', b, 16) != (1, 44):
            p.exit(4, 'Expected little-endian ELF32 TriCore relocatable object\n')
        subprocess.run([args.prefix + 'readelf', '-h', str(obj)], check=True)
        subprocess.run([args.prefix + 'objdump', '-d', str(obj)], check=True)
    print('PASS: TriCore C++ object generation (not a firmware link or boot test)')


if __name__ == '__main__':
    main()
