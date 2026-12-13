"""Read-only E38 main-flash backup comparison; no ECU access or file modification."""
import argparse
import hashlib
import json
from pathlib import Path

SIZE = 2 * 1024 * 1024

def audit(first, second):
    a, b = Path(first), Path(second)
    if a.samefile(b):
        raise ValueError('provide two distinct independently acquired reads')
    x, y = a.read_bytes(), b.read_bytes()
    def info(data):
        return {'bytes': len(data), 'sha256': hashlib.sha256(data).hexdigest(),
                'uniform': len(set(data)) <= 1}
    aa, bb = info(x), info(y)
    match = x == y
    ok = len(x) == len(y) == SIZE and match and not aa['uniform']
    return {'first': aa, 'second': bb, 'identical': match,
            'expected_main_flash_bytes': SIZE, 'backup_comparison_passed': ok,
            'flash_ready': False,
            'scope': 'main-flash backup comparison only; not checksum, layout, slave or recovery validation'}

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('first'); p.add_argument('second')
    args = p.parse_args()
    try:
        result = audit(args.first, args.second)
    except (OSError, ValueError) as exc:
        p.exit(2, str(exc) + '\n')
    print(json.dumps(result, indent=2))
    return 0 if result['backup_comparison_passed'] else 1

if __name__ == '__main__':
    raise SystemExit(main())
