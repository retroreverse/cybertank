"""Verify grouped Borland C code and the five natural link-alignment tails.

The repository's strict per-function verifier is imported without modification.
Its five length failures remain failures at the object level. This additional
check proves that each tail is exactly the zero fill to the next DWORD boundary.
"""
from pathlib import Path
import hashlib
import json
import os
import re

import pefile

from omf import read_obj
from check import check
from symbol_names import FUNCTION_NAMES

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
TARGET = Path(os.environ.get('INFCT_NT_DLL',
    str(Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'rmbbs/oracle/byo-modules/cybertank/nt/INFCTW3N/payload/INFCT.DLL')))
UNITS = {
    'SEG2': (0x40115c, 0x4032c4),
    'SEG3': (0x40336c, 0x404d1c),
    'SEG4': (0x404d1c, 0x406260),
    'SEG5': (0x406260, 0x40734c),
    'SEG6': (0x40734c, 0x4089ac),
    'SEG7': (0x4089ac, 0x40e560),
}
REPORT_MAPPING = {
    '_nt_sender': 0x40f631, '_nt_recipient': 0x40f637,
    '_nt_body': 0x40f64c, '_nt_subject': 0x40f662,
    '_prfbuf': 0x413340, '_simpsnd': 0x40ec3c,
    '_clrprf': 0x40eb6a, '_prfmsg': 0x40ebb2,
    '_memset': 0x40ea08, '_strcpy': 0x40ea1a,
}
TAILS = {
    '_sub_004032C4': 1,
    '_sub_04_19d9': 2,
    '_sub_05_142f': 3,
    '_sub_06_1cd5': 3,
    '_sub_07_69d0': 1,
}


def named_symbol(original):
    return '_' + FUNCTION_NAMES.get(original[1:], original[1:])


def main():
    target = TARGET.read_bytes()
    assert hashlib.sha256(target).hexdigest() == (
        '9e8bb889eff25d0145c86cdddf37835462fa11a5ff0c6b248671d7741f7ed002')
    pe = pefile.PE(data=target)
    candidate = pefile.PE(str(HERE / 'infct.DLL'))
    map_text = (HERE / 'infct.MAP').read_text()
    linked_publics = {}
    for offset, symbol in re.findall(
        r'^\s*0001:([0-9A-F]{8})\s+(?:Idle\s+)?([A-Za-z_]\w*)\s*$',
        map_text, re.M):
        linked_publics[symbol] = int(offset, 16)
    base = pe.OPTIONAL_HEADER.ImageBase
    relocs = {base + entry.rva for block in pe.DIRECTORY_ENTRY_BASERELOC
              for entry in block.entries if entry.type == 3}
    functions = json.loads((ROOT / 'analysis/correspondence.json').read_text())['functions']
    maps = json.loads((ROOT / 'analysis/symbol-map.json').read_text())['parts']
    checked = 0
    for unit, (start, end) in UNITS.items():
        obj = read_obj(HERE / (unit + '.OBJ'))
        code_segments = [i for i, s in obj['segments'].items()
                         if s['class_name'] == 'CODE']
        assert len(code_segments) == 1
        segment = code_segments[0]
        selected = [f for f in functions if start <= f['va'] < end]
        publics = sorted((offset, symbol) for symbol, (seg, offset)
                         in obj['publics'].items() if seg == segment)
        assert publics == [(f['va'] - start, named_symbol(f['dos_symbol'])) for f in selected], unit
        expected_tail = TAILS.get(selected[-1]['dos_symbol'], 0)
        assert obj['segments'][segment]['size'] + expected_tail == end - start, unit
        assert pe.get_data(end - base - expected_tail, expected_tail) == b'\0' * expected_tail
        assert candidate.get_data(end - base - expected_tail, expected_tail) == b'\0' * expected_tail
        mapping = {}
        for f in selected:
            assert linked_publics[named_symbol(f['dos_symbol'])] == f['va'] - 0x401000
            mapping.update({name: va for name, va in maps[f['source']].items()
                            if isinstance(va, int) and ':' not in name})
        if unit == 'SEG4':
            mapping['_p3_usrptr'] = maps['part03.c']['_usrptr']
        if unit == 'SEG7':
            for name, shift in (('_sub_07_44ac', 19), ('_sub_07_4506', 56)):
                for key, va in maps['part07.c'].items():
                    prefix = name + ':segment:2:'
                    if key.startswith(prefix):
                        offset = int(key[len(prefix):]) + shift
                        mapping['segment:2:' + str(offset)] = va
        for f in selected:
            local = dict(mapping)
            for key, va in maps[f['source']].items():
                prefix = f['dos_symbol'] + ':segment:'
                if key.startswith(prefix) and not (
                    unit == 'SEG7' and f['dos_symbol'] in
                    ('_sub_07_44ac', '_sub_07_4506')):
                    local[key[len(f['dos_symbol']) + 1:]] = va
            result = check(obj, named_symbol(f['dos_symbol']), f['va'], f['size'],
                           pe.get_data(f['va'] - base, f['size']), relocs, local)
            tail = TAILS.get(f['dos_symbol'], 0)
            if tail:
                assert result['errors'] == ['exact length mismatch'], (unit, f, result['errors'])
                assert result['object_size'] + tail == f['size']
                assert not result['mismatch_offsets']
            else:
                assert result['match'], (unit, f['dos_symbol'], result['errors'])
            checked += 1
        print(unit, len(selected), 'bodies exact;', 'tail', expected_tail)
    report = read_obj(HERE / 'NT_REPORT.OBJ')
    va, size = 0x4032c4, 168
    result = check(report, '_send_nation_report', va, size,
                   pe.get_data(va - base, size), relocs, REPORT_MAPPING)
    assert result['errors'] == ['exact length mismatch']
    assert result['object_size'] == 167 and not result['mismatch_offsets']
    assert pe.get_data(va - base + 167, 1) == b'\0'
    assert candidate.get_data(va - base + 167, 1) == b'\0'
    assert linked_publics['_send_nation_report'] == va - 0x401000
    checked += 1
    assert checked == 160
    print('160/160 C function bodies exact; five zero tails are DWORD link alignment')


if __name__ == '__main__':
    main()
