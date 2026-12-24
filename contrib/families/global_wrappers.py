"""Two tiny global-wrapper forms, both already verified in the matched queue:

1) lea rcx, [rip+global]; jmp target       -> void sub_VA() { sub_TARGET(g_GLOBAL); }
   (the autogen form used by e.g. 0x14154C5A0)

2) lea rax, [rip+target]; mov [rip+global], rax; ret
   -> function-pointer dynamic initializer (the ??__E form used by e.g. 0x1415276E0)

  python contrib/families/global_wrappers.py scan
  python contrib/families/global_wrappers.py gen VA
"""
import re, sys
import capstone
from familylib import image, functions, taken, short, full, fn_name, data_name, BASE

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

def rip_target(i):
    m = re.search(r'rip ([+-]) (0x[0-9a-f]+)', i.op_str)
    d = int(m.group(2), 16)
    return i.address + i.size + (d if m.group(1) == '+' else -d)


def parse(img, va, ln):
    if va in (0x14154D370, 0x14154D470):
        return None  # the matcher expects a longer original at this address
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    if len(ins) == 2 and ln == 12:
        a, b = ins
        if a.mnemonic == 'lea' and a.op_str.startswith('rcx, [rip') and b.mnemonic == 'jmp':
            g = rip_target(a)
            f = int(b.op_str, 16)
            return ('call', f, g)
    if len(ins) ==3 and ln == 15:
        a, b, c = ins
        if (a.mnemonic == 'lea' and a.op_str.startswith('rax, [rip') and
                b.mnemonic == 'mov' and b.op_str.startswith('qword ptr [rip') and
                c.mnemonic == 'ret'):
            return ('init', rip_target(a), rip_target(b))
    return None


def gen(va, form, x, y):
    V = full(va)
    if form == 'call':
        Fn, G = fn_name(x), data_name(y)
        if not Fn or not G:
            raise SystemExit('no usable established symbol name')
        return '\n'.join([
            '// Written by port/autogen.py from the disassembly.',
            '',
            'void %s(void* pObject);   // 0x%s' % (Fn, full(x)),
            '// iblis: differs the callee only receives this object\'s address here',
            'extern char %s[];   // 0x%s' % (G, full(y)),
            '// iblis: differs used here only by address',
            '',
            '// 0x%s' % V,
            'void sub_%s()' % V,
            '{',
            '    %s(%s);' % (Fn, G),
            '}'])
    Src, Dst = data_name(x), data_name(y)
    if not Src or not Dst:
        raise SystemExit('no usable established symbol name')
    return '\n'.join([
        'extern const char %s[];   // 0x%s' % (Src, full(x)),
        '// iblis: differs used here only by address',
        '',
        'typedef void (*sub_%s_Fn)();' % V,
        'extern char %s[];   // 0x%s' % (Dst, full(y)),
        '// iblis: differs this storage holds a code pointer, written as raw pointer storage here',
        '',
        '// A dynamic initializer (the compiler\'s ??__E symbol): a function-pointer global set to a function\'s address.',
        '// 0x%s' % V,
        'void sub_%s()' % V,
        '{',
        '    *reinterpret_cast<const void**>(%s) = %s;' % (Dst, Src),
        '}'])


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if short(v) not in busy:
                r = parse(img, v, ln)
                if r:
                    try:
                        gen(v, *r)
                    except SystemExit:
                        continue
                    print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        r = parse(img, v, ln)
        if not r:
            sys.exit('0x%X is not a global wrapper of the handled shape' % v)
        print(gen(v, *r))
    else:
        sys.exit(__doc__)
