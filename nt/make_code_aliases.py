"""Map recovered call targets to the corresponding reconstructed C routines."""
from pathlib import Path
import json
import os
import pefile
from symbol_names import FUNCTION_NAMES
from humanize_sources import rename_identifiers

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
symbols = json.loads((ROOT / 'analysis/symbol-map.json').read_text())['parts']
functions = {}
for part in symbols.values():
    for name, va in part.items():
        if name.startswith('_sub_') and ':' not in name and isinstance(va, int):
            functions[va] = name

aliases = {}
for part in symbols.values():
    for name, va in part.items():
        if name not in functions.values() and ':' not in name and isinstance(va, int) and va in functions:
            aliases[name] = functions[va]

lines = ['/* Recovered internal code aliases. */']
lines += [f'#define {name[1:]} {target[1:]}'
          for name, target in sorted(aliases.items())]
named_lines = rename_identifiers('\n'.join(lines) + '\n', FUNCTION_NAMES).splitlines()
# Once both spellings have the domain name, a self-alias serves no purpose.
named_lines = [line for line in named_lines
               if not (line.startswith('#define ') and
                       len(line.split()) == 3 and line.split()[1] == line.split()[2])]
(HERE / 'CODE_ALIASES.H').write_text('\n'.join(named_lines) + '\n')
print('internal code aliases', len(aliases))

target = Path(os.environ.get('INFCT_NT_DLL',
    str(Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'rmbbs/oracle/byo-modules/cybertank/nt/INFCTW3N/payload/INFCT.DLL')))
pe = pefile.PE(str(target))
imports = {entry.address: entry.name.decode()
           for group in pe.DIRECTORY_ENTRY_IMPORT for entry in group.imports
           if entry.name is not None}
data_aliases = {}
for part in symbols.values():
    for name, va in part.items():
        if name != imports.get(va) and ':' not in name and isinstance(va, int) and va in imports:
            data_aliases[name] = imports[va]
data_aliases['_p3_usrptr'] = '_usrptr'
for name in ('_p05_session', '_ct_session', '_p05_owner',
             '_ct06_account', '_ct_user_name'):
    data_aliases.pop(name, None)
lines = ['/* Map imported data names onto the authentic SDK exports. */']
lines += [f'#define {name[1:]} {target[1:]}'
          for name, target in sorted(data_aliases.items())]
(HERE / 'IMPORT_ALIASES.H').write_text('\n'.join(lines) + '\n')
print('imported data aliases', len(data_aliases))
