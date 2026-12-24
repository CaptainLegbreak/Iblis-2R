"""Tail thunks that MSVC makes for a class: vcall thunks (&Class::Slot) and adjustor thunks.

  python contrib/families/tail_thunks_compiler.py scan
  python contrib/families/tail_thunks_compiler.py gen VA
"""
import sys
import tail_thunks
from familylib import image, functions, taken, short, full, fn_name

NOT_TARGETS = ('middleware', 'protected', 'missing', 'reconstructed')
SKIP = {'14151C410'}


def _parse(v, ln):
    r = tail_thunks.parse(image(), v, ln)
    if not r or short(v) in SKIP:
        return None
    if r[0] == 'vcall':
        return r
    if r[0] == 'this' and r[1] < 0:
        if not fn_name(r[2]):
            return None
        return r
    return None


def gen(v, kind, *a):
    V = short(v)
    if kind == 'vcall':
        disp = a[0]
        slot = disp // 8
        cls = 'C_%s' % V
        out = ['// 0x%s thunk vcall:%s' % (full(v), cls),
               'struct %s' % cls, '{']
        for k in range(slot + 1):
            out.append('    virtual void Slot%d();' % k)
        out += ['};', '',
                'void (%s::*volatile gp_%s)() = &%s::Slot%d;' % (cls, V, cls, slot), '']
        return '\n'.join(out)
    if kind == 'this':
        delta, tva = a
        off = -delta
        name = fn_name(tva)
        ca, cb, cd = 'CA_%s' % V, 'CB_%s' % V, 'CD_%s' % V
        out = ['// 0x%s thunk adjustor:%s::%s' % (full(v), cd, name),
               'struct %s' % ca, '{',
               '    virtual void %s();' % name]
        if off > 8:
            out.append('    char pad[%d];' % (off - 8))
        out += ['};',
                'struct %s' % cb, '{',
                '    virtual void %s();' % name,
                '};',
                'struct %s : %s, %s' % (cd, ca, cb), '{',
                '    void %s() override;   // 0x%s' % (name, full(tva)),
                '    %s();' % cd,
                '};',
                '%s::%s() {}' % (cd, cd), '// non-original: constructor only makes the compiler emit the vtable thunk.', '']
        return '\n'.join(out)
    raise SystemExit('unhandled kind %s' % kind)


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, state, *_ in functions():
            v = int(va, 16)
            if state in NOT_TARGETS or short(v) in busy or short(v) in SKIP or ln > 40:
                continue
            r = _parse(v, ln)
            if r:
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        row = next(f for f in functions() if int(f[0], 16) == v)
        if row[2] in NOT_TARGETS:
            sys.exit('0x%X is %s: not a target' % (v, row[2]))
        r = _parse(v, row[1])
        if not r:
            sys.exit('0x%X is not a handled compiler thunk' % v)
        print(gen(v, *r))
    else:
        sys.exit(__doc__)
