"""Read-only PCM Hammer v1 E38 package audit. Never extracts or writes images."""
import argparse
import hashlib
import json
from pathlib import PurePosixPath
import zipfile

SIZE = 2 * 1024 * 1024

def audit(path):
    with zipfile.ZipFile(path) as z:
        names = z.namelist()
        if len(names) != len(set(names)):
            raise ValueError('duplicate ZIP members')
        for name in names:
            p = PurePosixPath(name)
            if p.is_absolute() or '..' in p.parts or '\\' in name:
                raise ValueError('invalid member path')
        if z.getinfo('manifest.json').file_size > 65536:
            raise ValueError('oversized manifest')
        m = json.loads(z.read('manifest.json'))
        if m.get('format') != 'pcmhammer/package' or m.get('formatVersion') != 1:
            raise ValueError('unsupported package format')
        controllers = m['controllers']
        if len(controllers) != 1 or controllers[0].get('moduleType') != 'E38':
            raise ValueError('expected single E38 controller')
        c = controllers[0]
        if type(c['id']) is not int or c['id'] < 1:
            raise ValueError('invalid controller ID')
        images = c['images']
        targets = [i['target'] for i in images]
        if len(set(targets)) != len(targets) or 'main' not in targets:
            raise ValueError('missing or duplicate target')
        reports = []
        for i in images:
            f = i['file']
            if not isinstance(f, str) or not f or '/' in f or '\\' in f or f in ('.', '..'):
                raise ValueError('invalid image name')
            member = f"{c['id']}/{f}"
            report = {'target': i['target'], 'present': member in names}
            if 'partNumber' in i:
                report['part_number'] = i['partNumber']
            if 'osid' in i:
                report['osid'] = i['osid']
            if report['present']:
                n = z.getinfo(member).file_size
                if n > SIZE:
                    raise ValueError('image exceeds supported size')
                data = z.read(member)
                digest = hashlib.sha256(data).hexdigest()
                report.update(bytes=n, sha256=digest,
                              size_matches=i.get('size') == n,
                              hash_matches=i.get('sha256') == digest,
                              nonuniform=len(set(data)) > 1)
            reports.append(report)
        main = next(r for r in reports if r['target'] == 'main')
        ok = (main.get('bytes') == SIZE and main.get('size_matches') and
              main.get('hash_matches') and main.get('nonuniform'))
        # Verify other archive members' CRCs too, with a bounded total size.
        if sum(i.file_size for i in z.infolist()) > 8 * SIZE:
            raise ValueError('oversized archive')
        if z.testzip() is not None:
            raise ValueError('archive CRC failure')
        return {'main_integrity_passed': bool(ok), 'images': reports,
                'independent_read_verified': False, 'flash_ready': False}

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('package'); args = p.parse_args()
    try:
        result = audit(args.package)
    except (OSError, ValueError, KeyError, TypeError, zipfile.BadZipFile) as e:
        p.exit(2, str(e) + '\n')
    print(json.dumps(result, indent=2))
    return 0 if result['main_integrity_passed'] else 1

if __name__ == '__main__':
    raise SystemExit(main())
