"""Audit generated source presentation, layouts and the complete linked file.

--self-test exercises each rejection path with in-memory mutations; no binary data
or protected table text is included in diagnostics.
"""
from pathlib import Path
import hashlib,json,re,sys
H=Path(__file__).resolve().parent
sys.path.insert(0,str(H/'gen'))
from csplit import split,tokens
import canon,names
SHA='b8b6622185c1edfe6e76adb4a8e6e2e4baee0c89b35dfb95b53775c9e939bbf3'
PLACE=re.compile(r'\b(?:sub_\w+|d\d\d_\w+|loc_\w+|lab_\w+|arg\d+|var\d+|tmp\d+|unk_\w+|pad_\w+)\b')
def check(text, addresses=None):
    code=' '.join(text[a:b] for k,a,b in tokens(text) if k not in ('ws','comment','str','chr'))
    assert not PLACE.search(code),'placeholder identifier'
    assert not re.search(r'\b(?:asm|__asm|__emit__)\b',code),'inline assembly'
    assert not re.search(r'\b0x[\da-fA-F]{2}\s*,\s*0x[\da-fA-F]{2}\s*,\s*0x[\da-fA-F]{2}\b',code),'raw byte run'
    # Require an explanation on every jump, not a file-level blanket annotation.
    for k,a,b in tokens(text):
        if k=='word' and text[a:b]=='goto':
            assert '(sic)' in text[b:text.index('\n',b) if '\n' in text[b:] else len(text)],'unexplained goto'
    count=0
    items=split(text)
    for i,it in enumerate(items):
        if it[0]!='func':continue
        # Pragmas may precede the author comment, which directly precedes the definition.
        prev=items[i-1][1]
        assert re.search(r'Original address: [\dA-F]{2}:[\dA-F]{4}\.\s*\*/\s*$',prev),'missing address comment'
        if addresses is not None:
            seg,off=addresses[it[2]]
            assert f'Original address: {seg:02X}:{off:04X}.' in prev,'incorrect function address'
        count+=1
    return count

def offsets(header):
    db=canon.DB();db.read(header.replace('ZONE_ROWS * ZONE_COLS','450'))
    count=0
    for m in re.finditer(r'typedef struct\s*\{(.*?)\}\s*(\w+)\s*;',header,re.S):
        st=db.typedefs[m[2]][1];fields={name:off for off,name,_ in canon.layout(st)[0]}
        for off,decl in re.findall(r'/\* \+0x([\dA-F]+) \*/\s*([^;]+);',m[1]):
            found=[name for name in fields if re.search(r'\b'+name+r'\b',decl)]
            assert found and fields[found[0]]==int(off,16),'incorrect field offset'
            count+=1
    assert count>100,'missing offset coverage'
    return count

def self_test(header):
    good='/* Describe the operation. Original address: 02:0000. */\nvoid example(void) { return; }\n'
    assert check(good)==1
    cases=[good.replace('example','sub_02_0000'),good.replace('return;','goto exit;'),good.replace('Original address:','Old address:'),good.replace('return;','__emit__(1);'),good.replace('return;','int data[]={0x01,0x02,0x03};')]
    for source in cases:
        try:check(source)
        except AssertionError:continue
        raise AssertionError('audit mutation escaped')
    try:offsets(header.replace('/* +0x00 */','/* +0xFF */',1))
    except AssertionError:pass
    else:raise AssertionError('offset mutation escaped')
    print('Audit self-tests: 6 rejection classes passed')

def main():
    total=0;gotos=0
    addresses={name:(seg,off) for seg,funcs in names.FUNCTIONS.items() for off,name in funcs.items()}
    for p in sorted(H.glob('G[0-9][0-9].C'))+sorted(H.glob('D[0-9][0-9].C'))+[H/'CYBTANK.H']:
        text=p.read_text('latin1');total+=check(text,addresses)
        gotos+=sum(k=='word' and text[a:b]=='goto' for k,a,b in tokens(text))
    assert total==sum(map(len,names.FUNCTIONS.values()))==162
    header=(H/'gen/cybtank.h').read_text();fields=offsets(header)
    for path in json.loads((H/'polish-baseline.json').read_text())['pruned']:assert not (H/path).exists(),'experiment debris returned'
    a=(H/'INFCT.DLL').read_bytes();b=(H/'orig-uncracked/INFCT.DLL').read_bytes()
    assert len(a)==129698 and a==b and hashlib.sha256(a).hexdigest()==SHA,'whole-DLL identity failed'
    if '--self-test' in sys.argv:self_test(header)
    print(f'PASS: 0 placeholders; {gotos} gotos, all (sic); {total}/162 comments; {fields} checked field annotations; exact DLL SHA-256 {SHA}')
if __name__=='__main__':main()
