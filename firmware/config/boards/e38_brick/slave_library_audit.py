"""Read-only identity check for E38 slave segments referenced by a PHZ."""
import argparse
import hashlib
import json
from pathlib import Path
import zipfile

SIZES = {'slave-os': 26752, 'slave-calibration': 1536}


def inspect_segment(data, part, target):
    if target not in SIZES or type(part) is not int or not 0 < part <= 0xffffffff:
        raise ValueError('invalid segment identity')
    ascii_hits = data.count(str(part).encode('ascii'))
    binary_hits = data.count(part.to_bytes(4, 'big'))
    result = dict(bytes=len(data), sha256=hashlib.sha256(data).hexdigest(),
                ascii_id_hits=ascii_hits, binary_id_hits=binary_hits,
                size_matches_reference=len(data) == SIZES[target],
                identity_candidate=bool(ascii_hits and binary_hits and len(data) == SIZES[target]))
    if target == 'slave-os' and len(data) >= 256:
        # Observed in two upstream library OS segments; not a universal header rule.
        first, second = data[:128], data[128:256]
        matching = sum(a == b for a, b in zip(first, second))
        result.update(header_pair_matching_bytes=matching,
                      observed_packaging_pattern=(first[:96] == second[:96] and
                                                  all(a != b for a, b in zip(first[96:], second[96:]))),
                      full_slave_flash=False)
    return result


def audit(package, directory):
    root = Path(directory)
    with zipfile.ZipFile(package) as z:
        if z.getinfo('manifest.json').file_size > 65536:
            raise ValueError('oversized manifest')
        m = json.loads(z.read('manifest.json'))
        if m.get('format') != 'pcmhammer/package' or m.get('formatVersion') != 1:
            raise ValueError('unsupported package')
        c, = m['controllers']
        if c.get('moduleType') != 'E38':
            raise ValueError('expected E38')
        results = {}
        for target in SIZES:
            i, = [i for i in c['images'] if i['target'] == target]
            part = i['partNumber']
            if type(part) is not int or not 0 < part <= 0xffffffff or i['file'] != f'{part}.bin':
                raise ValueError('unexpected segment reference')
            path = root / i['file']
            item = dict(part_number=part, file=i['file'], present=path.is_file())
            if item['present']:
                if path.stat().st_size > 65536:
                    raise ValueError('oversized segment')
                item.update(inspect_segment(path.read_bytes(), part, target))
            results[target] = item
    return dict(segments=results, both_identity_candidates=all(x.get('identity_candidate', False) for x in results.values()),
                compatibility_verified=False, flash_ready=False)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('package'); p.add_argument('library'); a = p.parse_args()
    print(json.dumps(audit(a.package, a.library), indent=2))
