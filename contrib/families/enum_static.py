"""Enum-type singletons: a function-local static object built by the shared EnumType constructor (0x1406655A0) from a
name, a descriptor's count (0x140665A70) and an entry table, given its own vtable, destroyed at exit; returns it.

    push rbx; sub rsp,20h; <TLS guard>; jle; <_Init_thread_header>; lea rcx,desc; call 140665A70; lea rbx,s;
    mov r8,rax; mov rcx,rbx; lea r9,entries; lea rdx,"Name"; call 1406655A0; lea rax,vtbl; lea rcx,dtor;
    mov [s],rax; call atexit; <_Init_thread_footer>; mov rax,rbx; ...; lea rax,s; ...           (159 bytes)

The retail build's profile-guided layout of the guard is reproduced by match.py (tools/pgo.py).

  python contrib/families/enum_static.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/enum_static.py gen VA   the candidate source on stdout
"""
import re, struct, sys
from familylib import image, functions, taken, short, full, BASE

SHAPE = re.compile(rb'\x40\x53\x48\x83\xec\x20\x65\x48\x8b\x04\x25\x58\x00\x00\x00\xba....\x48\x8b\x08\x8b\x04\x0a'
                   rb'\x39\x05....\x7e\x70\x48\x8d\x0d....\xe8....\x83\x3d....\xff\x75\x5b'
                   rb'\x48\x8d\x0d(....)\xe8(....)\x48\x8d\x1d(....)\x4c\x8b\xc0\x48\x8b\xcb'
                   rb'\x4c\x8d\x0d(....)\x48\x8d\x15(....)\xe8(....)\x48\x8d\x05(....)\x48\x8d\x0d(....)'
                   rb'\x48\x89\x05(....)\xe8....\x48\x8d\x0d....\xe8....\x48\x8b\xc3\x48\x83\xc4\x20\x5b\xc3'
                   rb'\x48\x8d\x05(....)\x48\x83\xc4\x20\x5b\xc3\Z', re.S)
DTOR = re.compile(rb'\x48\x8d\x05(....)\x48\x8d\x0d(....)\x48\x89\x05(....)\xe9(....)', re.S)


def parse(img, va, ln):
    if ln != 159:
        return None
    m = SHAPE.match(img.read(va - BASE, ln))
    if not m:
        return None
    t = lambda g: va + m.end(g) + struct.unpack('<i', m.group(g))[0]
    if t(2) != 0x140665A70 or t(6) != 0x1406655A0 or not (t(3) == t(9) == t(10)):
        return None
    name = img.cstr(t(5) - BASE)
    if not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', name):
        return None
    # the exit-time destructor: puts the same vtable back and tail-calls the base destructor
    dt = t(8)
    d = DTOR.match(img.read(dt - BASE, 26))
    if not d:
        return None
    u = lambda g: dt + d.end(g) + struct.unpack('<i', d.group(g))[0]
    if u(1) != t(7) or u(2) != t(3) or u(3) != t(3) or u(4) != 0x1406657F0:
        return None
    return dict(desc=t(1), entries=t(4), name=name, vtbl=t(7))


def gen(va, p):
    V = full(va)
    D, E, T = full(p['desc']), full(p['entries']), full(p['vtbl'])
    n = p['name']
    return '\n'.join([
        '// The %s enum type: built on first use from its name, its descriptor\'s count and its entry table.' % n,
        'struct EnumType_%s' % V, '{',
        '    EnumType_%s(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0' % V,
        '    ~EnumType_%s();   // 0x00000001406657F0' % V,
        '    const void* pVtbl;', '};', '',
        'long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70',
        'extern const char g_%s[];   // 0x%s' % (D, D),
        'extern const char g_%s[];   // 0x%s' % (E, E),
        'extern const char g_%s[];   // 0x%s' % (T, T), '',
        'struct %s_%s : EnumType_%s' % (n, V, V), '{',
        '    %s_%s() : EnumType_%s("%s", sub_0000000140665A70(g_%s), g_%s)' % (n, V, V, n, D, E),
        '    {', '        pVtbl = g_%s;' % T, '    }',
        '    ~%s_%s()' % (n, V), '    {', '        pVtbl = g_%s;' % T, '    }', '};', '',
        '// 0x%s' % V, 'EnumType_%s* sub_%s()' % (V, V), '{',
        '    static %s_%s s_tType;' % (n, V), '    return &s_tType;', '}'])


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if short(v) not in busy and parse(img, v, ln):
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        p = parse(img, v, ln)
        if not p:
            sys.exit('0x%X is not an enum-type singleton' % v)
        print(gen(v, p))
    else:
        sys.exit(__doc__)
