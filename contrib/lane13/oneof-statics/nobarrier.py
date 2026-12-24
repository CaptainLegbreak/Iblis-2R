#!/usr/bin/env python3
"""Rewrite this folder's protobuf_AssignDesc sources without the barrier: python3 contrib/lane13/oneof-statics/nobarrier.py <VA>...

Run from the repo root; writes work/<VA>/candidate.cpp. Our compiler folds a plain static table of oneof offsets to static data and the
guard goes. A table class that a function fills from the plain array and returns by value keeps both, and the bytes are the original's.
Offsets of plain fields in front of the oneof's are static data in the original (all zero in the image, so not known): that part of the
table stays an extern array and the class starts behind it.
"""
import os, re, sys

TABLE = '''#include <cstring>

// The offsets of a oneof's fields. The original has them in a plain static table that is filled at run time. Our compiler folds such a
// table to static data, so here a function makes the table and returns it by value.
template <int N>
struct FieldOffsets
{
    int aOffsets[N];

    FieldOffsets() {}
};

'''


def convert(s, va):
    a = s.index('extern "C" void _ReadWriteBarrier(void);')
    s = s[:a] + TABLE + s[s.index('struct GeneratedMessageReflection_1406A2350\n', a):]
    makers, starts = [], []
    while True:
        m = re.search(r'    static const int (g_[0-9A-F]+)\[(\d+)\] = \{\n(.*?)\n    \};\n', s, re.S)
        if not m:
            break
        name, body = m.group(1), m.group(3).replace('RuntimeOffset(DEFAULT', 'DEFAULT').replace(')),\n', '),\n', 1)
        rows = [x.strip().rstrip(',') for x in body.split('\n')]
        cls, inst = re.search(r'reinterpret_cast<const (\w+)\*>\((\w+)\)', body).groups()
        known = [r.replace('reinterpret_cast<const %s*>(%s)' % (cls, inst), 'pOneof') for r in rows if r != '0']
        lead, n = len(rows) - len(known), len(known)
        make = 'MakeOffsets_' + cls.split('Oneof_')[-1]
        makers.append('__forceinline FieldOffsets<%d> %s(const %s* pOneof)\n{\n    const int aOffsets[] = {\n%s\n    };\n'
                      '    FieldOffsets<%d> tOffsets;\n    memcpy(tOffsets.aOffsets, aOffsets, sizeof(aOffsets));\n    return tOffsets;\n}\n'
                      % (n, make, cls, '\n'.join('        %s,' % r for r in known), n))
        rest = s[m.end():]
        if lead:
            table = 'g_%016X' % (int(name[2:], 16) + 4 * lead)
            starts.append('// the same table from its start: %d plain field(s) first, as static data\nextern const int %s[];   // 0x%s\n'
                          % (lead, name, name[2:]))
        else:
            table, rest = name, re.sub(r'\b%s\b' % name, name + '.aOffsets', rest)
        s = s[:m.start()] + '    static const FieldOffsets<%d> %s(%s(reinterpret_cast<const %s*>(%s)));\n' % (n, table, make, cls, inst) + rest
    s = s.replace('// protobuf_AssignDesc: finds', '\n'.join(makers + starts) + '\n// protobuf_AssignDesc: finds')
    s = re.sub(r'struct String_1400357E0;\nString_1400357E0\* sub_000000014005EEE0\(.*\n',
               'struct String_1400357E0\n{\n    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0\n};\n', s)
    s = s.replace('sub_000000014005EEE0(reinterpret_cast<String_1400357E0*>(&message_), szText, N - 1);',
                  'reinterpret_cast<String_1400357E0*>(&message_)->append(szText, N - 1);')
    assert 'RuntimeOffset' not in s and 'sub_000000014005EEE0' not in s
    return s


for va in sys.argv[1:]:
    va = '%X' % int(va, 16)
    src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), va + '.cpp')).read()
    os.makedirs('work/' + va, exist_ok=True)
    open('work/%s/candidate.cpp' % va, 'w').write(convert(src, va))
