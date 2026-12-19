"""Temporary cloud diagnostic for scalar protobuf MergeFrom field-merge shapes."""
import os, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone
from familylib import image, functions
import protobuf_mergefrom_scalar as S

NL = chr(10)
VAS = (0x1411C5AE0, 0x1411765B0, 0x14074F2A0)


def replace_body(src, body):
    lines = src.splitlines()
    a = next(i for i, l in enumerate(lines) if 'GOOGLE_CHECK_NE(&from, this);' in l) + 1
    b = next(i for i in range(a, len(lines)) if 'sub_0000000140A7CDE0' in lines[i])
    out = lines[:a] + body.splitlines() + lines[b:]
    return NL.join(out) + NL


def make_body(fields, variant):
    lines = []
    by_bit = sorted(fields, key=lambda f: f['bit'])
    groups = []
    for f in by_bit:
        g = f['bit'] // 8
        if not groups or groups[-1][0] != g:
            groups.append([g, []])
        groups[-1][1].append(f)
    def cond(f):
        if variant in (7, 8):
            return 'from.HasBit(%d)' % f['bit']
        if variant == 9:
            return '((from.has_bits >> %d) & 1u) != 0' % f['bit']
        if variant in (1, 4, 5):
            return 'from.has_bits & %du' % f['mask']
        if variant == 0:
            return 'from.has_bits & 1u' if f['bit'] == 0 else '(from.has_bits >> %d) & 1u' % f['bit']
        if variant in (2, 3):
            return 'from.has_bits & %du' % f['mask']
        return '(from.has_bits >> %d) & 1u' % f['bit']
    def stmt(f):
        ty, _ = S.TYPES[f['kind']]
        if variant in (2, 3, 4):
            return 'has_bits |= %du; f_%x = from.f_%x;' % (f['mask'], f['off'], f['off'])
        return 'set_%x(from.f_%x);' % (f['off'], f['off'])
    use_groups = variant not in (5, 6)
    if use_groups:
        for g, fs in groups:
            if variant in (1, 2, 3, 4, 6):
                mask = 0xff << (8 * g)
            else:
                mask = 0xff << (8 * g)
            lines.append('    if (from.has_bits & 0x%xu)' % mask)
            lines.append('    {')
            for f in fs:
                lines.append('        if (%s)' % cond(f))
                lines.append('        {')
                lines.append('            ' + stmt(f))
                lines.append('        }')
            lines.append('    }')
    else:
        for f in by_bit:
            lines.append('    if (%s)' % cond(f))
            lines.append('    {')
            lines.append('        ' + stmt(f))
            lines.append('    }')
    return NL.join(lines)


VARIANTS = (
    (0, 'nested-shift-setter'),
    (1, 'nested-shift-direct'),
    (2, 'nested-mask-setter'),
    (3, 'nested-mask-direct'),
    (4, 'nested-shift-direct2'),
    (5, 'flat-shift-setter'),
    (6, 'flat-mask-setter'),
    (7, 'nested-HasBit-setter'),
    (8, 'nested-HasBit-direct'),
    (9, 'nested-neq-setter'),
)


def main():
    tools = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'tools')
    sys.path.insert(0, tools)
    from common import compile_unit, Obj, markers
    from match import Comparer, Mismatch
    img = image()
    funcs = {int(e[0], 16): e[1] for e in functions()}
    wd = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'work')
    os.makedirs(wd, exist_ok=True)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    for va in VAS:
        ln = funcs[va]
        parsed = S.parse(img, va, ln)
        base = S.gen(va, parsed)
        base = base.replace('    void MergeFrom(', '    bool HasBit(int nIndex) const { return (has_bits >> nIndex) & 1; }\n    void MergeFrom(', 1)
        print('DIAG TARGET %X len=%d fields=%d' % (va, ln, len(parsed['fields'])))
        for vi, vname in VARIANTS:
            body = make_body(parsed['fields'], vi)
            src = replace_body(base, body)
            srcp = os.path.join(wd, 'pbscalar_%X_%d.cpp' % (va, vi))
            objp = os.path.join(wd, 'pbscalar_%X_%d.obj' % (va, vi))
            open(srcp, 'w').write(src)
            ok, out = compile_unit(srcp, objp)
            if not ok:
                print('DIAG V%d %X compile failed %s' % (vi, va, out[-200:]))
                continue
            obj = Obj(objp)
            defs, refs = markers(srcp)
            c = Comparer(img, obj, defs, refs)
            tsym = [s for s in obj.functions() if 'MergeFrom' in s['name']]
            sec, start, end = obj.extent(tsym[0])
            code = sec['data'][start:end]
            try:
                c.reference(tsym[0], va, 0, 'target')
                status = 'MATCH EQUAL'
            except Mismatch as m:
                status = 'MISMATCH ' + str(m)
            print('DIAG V%d %X %s len=%d' % (vi, va, status, len(code)))
            if vi == 0 and va in (0x1411C5AE0, 0x1411765B0, 0x14074F2A0):
                for i in md.disasm(code, va):
                    off = i.address - va
                    if off < 0x260:
                        print('DIAG OUR V%d %X %04X %-8s %s' % (vi, va, off, i.mnemonic, i.op_str))


if __name__ == '__main__':
    sys.stdout = sys.stderr
    main()
