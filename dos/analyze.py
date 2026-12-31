"""Read-only NE layout and whole-file comparison for the Cybertank link work."""
import os
from collections import Counter
from pathlib import Path
import hashlib
import json
import sys

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
ORIGINAL = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'rmbbs/oracle/byo-modules/cybertank/dos/TRM-CBTK/INFCT.DLL'
sys.path.insert(0, str(ROOT / 'build/verification_tools'))
from ne_parse import parse

LIBS = [Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research/rsy-100p1/toolchain/WG20DLIB/GALIMP.LIB',
        Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research/rsy-100p1/toolchain/WG20DLIB/GSBLIMP.LIB',
        Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research/mbbs-62-td/toolchain/RUN286/BC3/LIB/PHAPI.LIB']


def inventory(path):
    raw = path.read_bytes()
    ne = parse(path, LIBS)
    relocs = Counter(r['segment'] for r in ne['relocations'])
    result = {
        'path': str(path), 'size': len(raw), 'sha256': hashlib.sha256(raw).hexdigest(),
        'alignment_shift': ne['alignment_shift'], 'auto_data_seg': ne['auto_data_seg'],
        'modules': ne['modules'], 'exports': ne['exports'], 'names': ne['names'],
        'import_relocations': len(ne['imports']), 'relocation_sites': len(ne['relocations']),
        'segments': [dict(s, relocation_sites=relocs[s['segment']],
                          sha256=hashlib.sha256(raw[s['file_offset']:s['file_offset'] + s['size']]).hexdigest())
                     for s in ne['segments']],
    }
    return result


def compare(candidate):
    a = ORIGINAL.read_bytes()
    b = candidate.read_bytes()
    overlap = min(len(a), len(b))
    diffs = [i for i in range(overlap) if a[i] != b[i]]
    diff_count = len(diffs) + abs(len(a) - len(b))
    original = inventory(ORIGINAL)
    groups = []
    for s in original['segments']:
        start, end = s['file_offset'], s['file_offset'] + s['size']
        count = sum(start <= i < end for i in diffs) + max(0, min(end, len(a)) - max(start, len(b)))
        groups.append({'segment': s['segment'], 'byte_diffs_at_same_file_offset': count})
    header_end = min(x['file_offset'] for x in original['segments'] if x['file_offset'])
    return {'candidate': str(candidate), 'candidate_sha256': hashlib.sha256(b).hexdigest(),
            'candidate_size': len(b), 'original_sha256': original['sha256'],
            'original_size': len(a), 'exact_byte_diff_count': diff_count,
            'common_length_diffs': len(diffs), 'length_delta': len(b) - len(a),
            'first_diffs': diffs[:32], 'header_diffs': sum(i < header_end for i in diffs),
            'original_segment_regions': groups}


if __name__ == '__main__':
    (HERE / 'original_inventory.json').write_text(json.dumps(inventory(ORIGINAL), indent=2))
    if len(sys.argv) > 1:
        candidate = Path(sys.argv[1])
        report = compare(candidate)
        (HERE / 'comparison.json').write_text(json.dumps(report, indent=2))
        print(json.dumps(report, indent=2))
    else:
        print((HERE / 'original_inventory.json').read_text()[:1000])
