"""Temporary cloud diagnostic for scalar protobuf MergeFrom field-merge shapes."""
import os, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone
from familylib import image, functions
import protobuf_mergefrom_scalar as S

NL = chr(10)
VAS = (0x1411C5AE0, 0x1411765B0)


def replace_body(src, body):
    lines = src.splitlines()
    a = next(i for i, l in enumerate(lines) if 'GOOGLE_CHECK_NE(&from, this);' in l) + 1
    b = next(i for i in range(a, len(lines)) if 'sub_0000000140A7CDE0' in lines[i])
    return NL.join(lines[:a] + body.splitlines() + lines[b:]) + NL


def add_has_methods(src, fields, style):
    methods = []
    for f in fields:
        if style == 'mask':
            expr = '(has_bits & %du) != 0' % f['mask']
        elif style == 'shift':
            expr = '((has_bits >> %d) & 1u) != 0' % f['bit']
        elif style == 'maskcmp':
            expr = '(has_bits & %du) == %du' % (f['mask'], f['mask'])
        else:
            expr = '((has_bits & %du) >> %d) != 0' % (f['mask'], f['bit'])
        methods.append('    bool has_%x() const { return %s; }' % (f['off'], expr))
    lines = src.splitlines()
    i = next(i for i, l in enumerate(lines) if l.strip().startswith('void MergeFrom(const Message_'))
    return NL.join(lines[:i] + methods + lines[i:]) + NL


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
        if variant == 1:
            return 'from.has_bits & 1u' if f['bit'] == 0 else '((from.has_bits & %du) >> %d)' % (f['mask'], f['bit'])
        if variant == 2:
            return '(from.has_bits & %du) != 0u' % f['mask']
        if variant == 3:
            return 'from.has_%x()' % f['off']
        if variant == 4:
            return 'from.has_%x()' % f['off']
        if variant == 5:
            return 'from.has_%x()' % f['off']
        if variant == 6:
            return 'from.has_%x()' % f['off']
        if variant == 7:
            return '((from.has_bits >> %d) & 1u) == 1u' % f['bit'] if f['bit'] else 'from.has_bits & 1u'
        if variant == 8:
            return '((from.has_bits & %du) >> %d) == 1u' % (f['mask'], f['bit']) if f['bit'] else 'from.has_bits & 1u'
        return 'from.has_bits & %du' % f['mask']
    def stmt(f):
        return 'set_%x(from.f_%x);' % (f['off'], f['off'])
    for g, fs in groups:
        mask = 0xff << (8 * g)
        lines.append('    if (from.has_bits & 0x%xu)' % mask)
        lines.append('    {')
        for f in fs:
            lines.append('        if (%s)' % cond(f))
            lines.append('        {')
            lines.append('            ' + stmt(f))
            lines.append('        }')
        lines.append('    }')
    return NL.join(lines)


VARIANTS = (
    (0, 'baseline'),
    (1, 'mask-shift'),
    (2, 'mask-nonzero'),
    (3, 'has-mask'),
    (4, 'has-shift'),
    (5, 'has-maskcmp'),
    (6, 'has-maskshift'),
    (7, 'shift-cmp'),
    (8, 'mask-shift-cmp'),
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
        print('DIAG TARGET %X len=%d fields=%d' % (va, ln, len(parsed['fields'])))
        for vi, vname in VARIANTS:
            body = make_body(parsed['fields'], vi)
            src = replace_body(base, body)
            style = {3: 'mask', 4: 'shift', 5: 'maskcmp', 6: 'maskshift'}.get(vi)
            if style:
                src = add_has_methods(src, parsed['fields'], style)
            srcp = os.path.join(wd, 'pbscalar_%X_%d.cpp' % (va, vi))
            objp = os.path.join(wd, 'pbscalar_%X_%d.obj' % (va, vi))
            open(srcp, 'w').write(src)
            ok, out = compile_unit(srcp, objp)
            if not ok:
                print('DIAG V%d %X compile failed %s' % (vi, va, out[-250:]))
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
            print('DIAG V%d %s %X %s len=%d' % (vi, vname, va, status, len(code)))
            if va == 0x1411C5AE0 and vi in (0, 3, 4):
                for i in md.disasm(code, va):
                    off = i.address - va
                    if 0x110 <= off < 0x170:
                        print('DIAG OUR V%d %X %04X %-8s %s' % (vi, va, off, i.mnemonic, i.op_str))


if __name__ == '__main__':
    sys.stdout = sys.stderr
    main()
