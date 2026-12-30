"""Regression tests for identifier-only generation, including macro/alias views."""
import re
import unittest

from canonical_members import canonicalize
from humanize_sources import member_offsets, rename_identifiers


class HumanizationTests(unittest.TestCase):
    def test_strings_are_immutable_and_guards_follow_functions(self):
        source = '#ifdef CT_BUILD_sub_02_0000\nvoid sub_02_0000(void);\nchar *s="sub_02_0000";\n'
        result = rename_identifiers(source, {'sub_02_0000': 'init__infct'})
        self.assertIn('CT_BUILD_init__infct', result)
        self.assertIn('void init__infct(void)', result)
        self.assertIn('"sub_02_0000"', result)

    def test_typed_aliases_nested_expressions_and_macro_bodies(self):
        source = '''
typedef struct { short speed, armor; } Vehicle;
typedef struct { short speed, armor; } P05Tank;
Vehicle *v;
P05Tank *p;
#define CURRENT (v->speed + p->speed)
int read_views(void) {
    typedef Vehicle LocalView;
    LocalView *q = v;
    return q[0].speed + ((LocalView *)v)->armor + p->armor + CURRENT;
}
'''
        result = canonicalize(source)
        self.assertIn('short max_damage, chassis;', result)
        self.assertIn('short top_speed, max_damage;', result)
        self.assertIn('#define CURRENT (v->max_damage + p->top_speed)', result)
        self.assertIn('q[0].max_damage', result)
        self.assertIn('((LocalView *)v)->chassis', result)
        self.assertIn('p->max_damage', result)

    def test_nt_offsets_alignment_and_nested_union_views(self):
        source = '''#pragma pack(4)
typedef struct { char a; short b; int c; } Row;
typedef union { Row rows[2]; struct { char x; int y; } view; } Overlay;
typedef struct { char tag; Overlay state; char unknown14[4]; } Envelope;
'''
        result = member_offsets(source)
        self.assertRegex(result, r'\+0x02 \*/ b')
        self.assertRegex(result, r'\+0x04 \*/ c')
        self.assertRegex(result, r'\+0x04 \*/ state')
        self.assertRegex(result, r'\+0x14 \*/ unk_0x14')

    def test_unexplained_live_fields_fail_closed(self):
        with self.assertRaisesRegex(ValueError, 'read/write of unexplained'):
            member_offsets('typedef struct { int unknown00; } Row;\nint f(Row *r){return r->unknown00;}')


if __name__ == '__main__':
    unittest.main()
