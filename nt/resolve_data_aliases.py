"""Redirect shard-local data names to their single C allocation.

Keep the original declarations and field names.  At each use, a C lvalue of
the shard's declared type is formed over the target-address-ordered object.
"""
import os
from collections import defaultdict
from pathlib import Path
import json
import re

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
symbols = json.loads((ROOT / 'analysis/symbol-map.json').read_text())['parts']
groups = defaultdict(list)
for part in symbols.values():
    for name, va in part.items():
        if ':' in name or not isinstance(va, int):
            continue
        if 0x40f000 <= va < 0x4119a0 or 0x4124e4 <= va < 0x412d48:
            if name not in groups[va]:
                groups[va].append(name)
aliases = {name[1:]: names[0][1:] for names in groups.values()
           for name in names[1:]}
aliases.pop('ct_midnight_log_file', None)


def matching(text, start, left, right):
    depth = 0
    for i in range(start, len(text)):
        if text[i] == left:
            depth += 1
        elif text[i] == right:
            depth -= 1
            if depth == 0:
                return i
    raise ValueError('unbalanced source')


def declaration(source, name):
    pattern = r'^\s*extern\b[^;\n]*\b' + re.escape(name) + r'\b[^;\n]*;'
    match = re.search(pattern, source, re.M)
    if not match:
        return None
    line = match.group().strip()[7:-1].strip()
    first = re.search(r'\b[A-Za-z_]\w*\s*(?:\[[^]]*\])?\s*(?:,|$)', line)
    if not first:
        return None
    prefix = line[:first.start()].strip()
    member = re.search(r'\b' + re.escape(name) + r'\b(\[[^]]*\])?', line)
    if not member:
        return None
    suffix = member.group(1) or ''
    return prefix, suffix


def references(body):
    """Find identifier uses, excluding comments, literals and member names."""
    found = set()
    i = 0
    state = 'code'
    while i < len(body):
        c = body[i]
        pair = body[i:i+2]
        if state == 'code':
            if pair == '/*': state = 'comment'; i += 2; continue
            if pair == '//': state = 'line'; i += 2; continue
            if c in ('"', "'"): state = c; i += 1; continue
            if c.isalpha() or c == '_':
                j = i + 1
                while j < len(body) and (body[j].isalnum() or body[j] == '_'):
                    j += 1
                name = body[i:j]
                preceding = body[:i].rstrip()
                if name in aliases and not (preceding.endswith('.') or preceding.endswith('->')):
                    found.add(name)
                i = j; continue
        elif state == 'comment' and pair == '*/': state = 'code'; i += 2; continue
        elif state == 'line' and c == '\n': state = 'code'
        elif state in ('"', "'"):
            if c == '\\': i += 2; continue
            if c == state: state = 'code'
        i += 1
    return found


def rewrite_body(body, expressions):
    # Replace only bare identifiers.  Keep struct members intact.
    pieces = []
    i = 0
    state = 'code'
    while i < len(body):
        c = body[i]
        pair = body[i:i+2]
        if state == 'code':
            if pair == '/*': state = 'comment'; pieces.append(pair); i += 2; continue
            if pair == '//': state = 'line'; pieces.append(pair); i += 2; continue
            if c in ('"', "'"): state = c; pieces.append(c); i += 1; continue
            if c.isalpha() or c == '_':
                j = i + 1
                while j < len(body) and (body[j].isalnum() or body[j] == '_'):
                    j += 1
                name = body[i:j]
                preceding = ''.join(pieces).rstrip()
                if name in expressions and not (preceding.endswith('.') or preceding.endswith('->')):
                    pieces.append(expressions[name])
                else:
                    pieces.append(name)
                i = j; continue
        elif state == 'comment' and pair == '*/': state = 'code'; pieces.append(pair); i += 2; continue
        elif state == 'line' and c == '\n': state = 'code'
        elif state in ('"', "'"):
            if c == '\\': pieces.append(body[i:i+2]); i += 2; continue
            if c == state: state = 'code'
        pieces.append(c)
        i += 1
    return ''.join(pieces)


def transform(source, functions):
    common = (ROOT / 'src/common.h').read_text()
    changes = []
    required = set()
    for function in functions:
        for match in re.finditer(r'\b' + re.escape(function) + r'\s*\(', source):
            close = matching(source, source.index('(', match.start()), '(', ')')
            opening = close + 1
            while opening < len(source) and source[opening].isspace():
                opening += 1
            if opening >= len(source) or source[opening] != '{':
                continue
            ending = matching(source, opening, '{', '}')
            body = source[opening + 1:ending]
            names = references(body)
            if not names:
                break
            declarations = []
            expressions = {}
            for name in sorted(names):
                info = declaration(source, name) or declaration(common, name)
                if info is None:
                    names.remove(name)
                    continue
                prefix, suffix = info
                declarations.append('typedef ' + prefix + ' AliasType_' + name + ';')
                canonical = aliases[name]
                address = canonical if re.search(r'^#define\s+' + re.escape(canonical) + r'\b', source, re.M) else '&' + canonical
                if suffix:
                    expressions[name] = '((AliasType_' + name + ' *)' + address + ')'
                else:
                    expressions[name] = '(*(AliasType_' + name + ' *)' + address + ')'
                if name == 'current_actor':
                    expressions[name] = canonical
                if aliases[name] != 'ct_weapon' and not (declaration(source, aliases[name]) or declaration(common, aliases[name])):
                    required.add(aliases[name])
            replacement = '\n    ' + '\n    '.join(declarations) + '\n' + rewrite_body(body, expressions)
            changes.append((opening + 1, ending, replacement))
            break
    for start, end, replacement in sorted(changes, reverse=True):
        source = source[:start] + replacement + source[end:]
    # Macros expand inside functions, so aliases in their replacement text
    # need the same redirection with a file-scope type declaration.
    macro_names = set()
    for line in source.splitlines():
        if line.startswith('#define '):
            fields = line.split(None, 2)
            if len(fields) == 3:
                macro_names.update(set(re.findall(r'\b[A-Za-z_]\w*\b', fields[2])) & aliases.keys())
    for name in sorted(macro_names):
        info = declaration(source, name) or declaration(common, name)
        if info is None:
            continue
        prefix, suffix = info
        canonical = aliases[name]
        address = canonical if re.search(r'^#define\s+' + re.escape(canonical) + r'\b', source, re.M) else '&' + canonical
        expression = ('((AliasType_' + name + ' *)' + address + ')' if suffix else
                      '(*(AliasType_' + name + ' *)' + address + ')')
        if name == 'current_actor':
            expression = canonical
        lines = source.splitlines(keepends=True)
        for i, line in enumerate(lines):
            if line.startswith('#define '):
                fields = line.split(None, 2)
                if len(fields) == 3:
                    front = fields[0] + ' ' + fields[1] + ' '
                    lines[i] = front + re.sub(r'\b' + re.escape(name) + r'\b',
                                              lambda _match: expression, fields[2])
        source = ''.join(lines)
        marker = re.search(r'^\s*extern\b[^;\n]*\b' + re.escape(name) + r'\b[^;\n]*;[ \t]*\n', source, re.M)
        if marker:
            source = source[:marker.end()] + 'typedef ' + prefix + ' AliasType_' + name + ';\n' + source[marker.end():]
        if canonical != 'ct_weapon' and not (declaration(source, canonical) or declaration(common, canonical)):
            required.add(canonical)
    if re.search(r'extern\s+CtActor07\s*\*\s*current_actor\s*;', source):
        source = re.sub(r'extern\s+CtActor07\s*\*\s*current_actor\s*;',
                        'extern CtActor07 *ct_current;', source)
        required.discard('ct_current')
    source = ''.join('extern unsigned char ' + name + '[];\n' for name in sorted(required)) + source
    return source
