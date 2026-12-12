"""Global teardown functions that delete owned objects through their virtual destructors:

    sub rsp,28h; { mov rcx,[g]; test rcx,rcx; je; mov rax,[rcx]; mov edx,1; call [rax] } ... last one tail-jumps

  python contrib/families/delete_globals.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/delete_globals.py gen VA   the candidate source on stdout
"""
import re, struct, sys
from familylib import image, functions, taken, short, full, BASE

BLOCK = re.compile(rb'\x48\x8b\x0d(....)\x48\x85\xc9\x74.\x48\x8b\x01\xba\x01\x00\x00\x00', re.S)
TAIL = b'\x48\x83\xc4\x28\x48\xff\x20\x48\x83\xc4\x28\xc3'


def parse(img, va, ln):
    b = img.read(va - BASE, ln)
    if not b.startswith(b'\x48\x83\xec\x28'):
        return None
    pos, gs = 4, []
    while True:
        m = BLOCK.match(b, pos)
        if not m:
            return None
        gs.append(va + pos + 7 + struct.unpack('<i', m.group(1))[0])
        pos = m.end()
        if b[pos:pos + 2] == b'\xff\x10':
            pos += 2
            continue
        return gs if b[pos:] == TAIL else None


def gen(va, gs):
    V = full(va)
    out = ['// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).',
           'struct Deletable_%s' % V, '{', '    virtual ~Deletable_%s();' % V, '};', '']
    for g in dict.fromkeys(gs):
        out.append('extern Deletable_%s* g_%s;   // 0x%s' % (V, full(g), full(g)))
    out += ['', '// 0x%s' % V, 'void sub_%s()' % V, '{'] + ['    delete g_%s;' % full(g) for g in gs] + ['}']
    return '\n'.join(out)


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if ln <= 400 and short(v) not in busy and parse(img, v, ln):
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        gs = parse(img, v, ln)
        if not gs:
            sys.exit('0x%X is not a global-delete function' % v)
        print(gen(v, gs))
    else:
        sys.exit(__doc__)
