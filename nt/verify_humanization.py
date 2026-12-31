"""Audit generated source without printing literals or private lookup tables."""
import os
from pathlib import Path
import hashlib
import json
import re

from humanize_sources import LEXEMES, member_offsets
from symbol_names import FUNCTION_NAMES

HERE = Path(__file__).resolve().parent
ACTIVE = ('SEG2.C', 'SEG3.C', 'SEG4.C', 'SEG5.C', 'SEG6.C', 'SEG7.C',
          'U2.C', 'U7.C', 'XDATA.C', 'XBSS.C', 'REG.C', 'NT_REPORT.C',
          'VALIDATE.C', 'common.h', 'nt.h', 'CODE_ALIASES.H', 'IMPORT_ALIASES.H')
PLACEHOLDERS = {
    'sub': r'\bsub_\w+', 'g': r'\bg_\w+', 's': r'\bs_\w+',
    'loc': r'\bloc_\w+', 'arg1_arg2': r'\barg[12]\b',
    'unknown_reserved': r'\b(?:unknown\w*|reserved\w*)\b',
}
OFFSETS = re.compile(r'/\* \+0x([0-9A-F]+) \*/\s*(\w+)')


def audit():
    functions = json.loads((Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'analysis/correspondence.json').read_text())['functions']
    by_name = {}
    for function in functions:
        old = function['dos_symbol'][1:]
        name = FUNCTION_NAMES.get(old, old)
        previous = by_name.setdefault(name, function['va'])
        assert previous == function['va'], 'different function addresses share ' + name
    by_name.update({'send_nation_report': 0x4032c4, 'check_activation': 0x40e8e0,
                    'decode_activation': 0x40e933, 'find_activation': 0x40e977})
    counts = dict.fromkeys(PLACEHOLDERS, 0)
    offset_count = body_notes = unknown_fields = 0
    definition = re.compile(r'^(?:static\s+)?(?:void|int|short|long|char)\b[^;{}\n]*?\b('
                            + '|'.join(re.escape(n) for n in by_name)
                            + r')\s*\([^;{}]*\)\s*\n\{', re.M)
    for name in ACTIVE:
        source = (HERE / name).read_text()
        for key, pattern in PLACEHOLDERS.items():
            # String contents can contain ordinary English such as "unknown".
            text = LEXEMES.sub(lambda m: '' if m.group().startswith(('"', "'")) else m.group(), source)
            counts[key] += len(re.findall(pattern, text))
        assert 'sub_' not in source, name + ': residual function placeholder'
        code = LEXEMES.sub(lambda m: '' if m.group().startswith(('"', "'", '/*', '//')) else m.group(), source)
        assert not re.search(r'\b(?:asm|__asm|__emit__)\b', code), name + ': inline assembly'
        assert not re.search(r'(?:\b0x[0-9a-fA-F]{2}\s*,\s*){2}0x[0-9a-fA-F]{2}\b', code), name + ': raw byte run'
        observed = OFFSETS.findall(source)
        without = re.sub(r'/\* \+0x[0-9A-F]+ \*/\s*', '', source)
        expected = OFFSETS.findall(member_offsets(without))
        assert observed == expected, name + ': missing or incorrect member offset'
        offset_count += len(observed)
        unknown_fields += len(re.findall(r'\bunk_0x[0-9A-F]+\b', code))
        assert not re.search(r'(?:->|\.)\s*unk_0x[0-9A-F]+\b', code), name + ': unexplained live field'
        for match in definition.finditer(source):
            tail = source[:match.start()].rstrip()
            expected_end = 'Original address: 0x%08X.\n */' % by_name[match[1]]
            assert tail.endswith(expected_end), name + ': missing function address for ' + match[1]
            body_notes += 1
    assert not any(counts.values()), 'placeholder counts: ' + str(counts)
    baseline = json.loads((HERE / 'humanization-baseline.json').read_text())
    for path, digest in baseline['upstream_hashes'].items():
        assert hashlib.sha256((HERE / path).read_bytes()).hexdigest() == digest, 'upstream source changed'
    result = {'counts': counts, 'offset_annotations': offset_count,
              'function_comment_blocks': body_notes, 'unread_offset_fields': unknown_fields}
    (HERE / 'humanization-result.json').write_text(json.dumps(result, indent=2) + '\n')
    print('Source audit:', len(ACTIVE), 'files;', body_notes, 'function notes;',
          offset_count, 'member offsets;', unknown_fields, 'unread offset fields; placeholders', counts)


if __name__ == '__main__':
    audit()
