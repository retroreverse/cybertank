"""Report raw PE region differences without modifying either DLL."""
from pathlib import Path
import hashlib
import json
import os

import pefile

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
TARGET = Path(os.environ.get('INFCT_NT_DLL',
    str(Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'rmbbs/oracle/byo-modules/cybertank/nt/INFCTW3N/payload/INFCT.DLL')))
CANDIDATE = HERE / 'infct.DLL'


def diff(a, b):
    return sum(x != y for x, y in zip(a, b)) + abs(len(a) - len(b))


def main():
    target = TARGET.read_bytes()
    candidate = CANDIDATE.read_bytes()
    target_pe = pefile.PE(data=target)
    candidate_pe = pefile.PE(data=candidate)
    target_sections = {s.Name.rstrip(b'\0').decode(): s.get_data()
                       for s in target_pe.sections}
    candidate_sections = {s.Name.rstrip(b'\0').decode(): s.get_data()
                          for s in candidate_pe.sections}
    report = {
        'target_sha256': hashlib.sha256(target).hexdigest(),
        'candidate_sha256': hashlib.sha256(candidate).hexdigest(),
        'target_size': len(target),
        'candidate_size': len(candidate),
        'total_byte_diff': diff(target, candidate),
        'pe_header_byte_diff': diff(target[:0x400], candidate[:0x400]),
        'regions': {
            name: {
                'target_bytes': len(target_sections.get(name, b'')),
                'candidate_bytes': len(candidate_sections.get(name, b'')),
                'byte_diff': diff(target_sections.get(name, b''),
                                  candidate_sections.get(name, b'')),
            }
            for name in ('CODE', 'DATA', '.idata', '.edata', '.reloc')
        },
    }
    (HERE / 'exact-result.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))
    return 0 if report['total_byte_diff'] == 0 else 1


if __name__ == '__main__':
    raise SystemExit(main())
