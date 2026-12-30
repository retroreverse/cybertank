"""Run the original grouped-code verifier with canonical data names in scope.

The function-level verifier stays unchanged.  Source-level data aliases now
refer to the canonical allocation, whose addresses are recovered in the same
symbol map; shard-specific mappings retain precedence for overloaded names.
"""
import json
import re

import verify_code
from symbol_names import GLOBALS, FUNCTION_NAMES

parts = json.loads((verify_code.ROOT / 'analysis/symbol-map.json').read_text())['parts']
data = {name: va for part in parts.values() for name, va in part.items()
        if isinstance(va, int) and ':' not in name and 0x40f000 <= va < 0x413000}
data.update({'_' + new: data['_' + old] for old, new in GLOBALS.items() if '_' + old in data})
data.update({name: int(name.rsplit('_', 1)[1], 16)
             for name in re.findall(r'\b_nt_text_[0-9a-f]+\b',
                                    (verify_code.HERE / 'infct.MAP').read_text())})
original_check = verify_code.check


def check(obj, symbol, va, size, target, relocations, mapping):
    resolved = dict(data)
    resolved.update(mapping)
    resolved.update({'_' + FUNCTION_NAMES[name[1:]]: va
                     for name, va in list(resolved.items())
                     if name.startswith('_') and name[1:] in FUNCTION_NAMES})
    return original_check(obj, symbol, va, size, target, relocations, resolved)


verify_code.check = check

if __name__ == '__main__':
    verify_code.main()
