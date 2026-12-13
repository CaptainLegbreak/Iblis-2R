"""At-exit destructors of a global tagged slot (0x140069E80's body on a global): bit 0 set means the slot holds a heap
pointer (tag cleared, nothing to do when null), otherwise the object lives in the slot itself. Destroy(0) through
slot 0 of its vtable, then sub_14005F1C0 frees the storage and resets the tag:

    sub rsp,28h; mov rcx,[g]; test cl,1; je in; and rcx,-2; jne go; add rsp,28h; ret; in: lea rcx,[g];
    go: mov rax,[rcx]; xor edx,edx; call [rax]; lea rcx,[g]; add rsp,28h; jmp sub_14005F1C0        (57 bytes)

  python contrib/families/tagged_slot.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/tagged_slot.py gen VA   the candidate source on stdout
"""
import re, struct, sys
from familylib import image, functions, taken, short, full, BASE

PAT = re.compile(rb'\x48\x83\xec\x28\x48\x8b\x0d(....)\xf6\xc1\x01\x74\x0b\x48\x83\xe1\xfe\x75\x0c\x48\x83\xc4\x28\xc3'
                 rb'\x48\x8d\x0d(....)\x48\x8b\x01\x33\xd2\xff\x10\x48\x8d\x0d(....)\x48\x83\xc4\x28\xe9(....)\Z', re.S)
RELEASE = 0x14005F1C0


def parse(img, va, ln):
    if ln != 57:
        return None
    m = PAT.match(img.read(va - BASE, ln))
    if not m:
        return None
    rel = lambda g: va + m.end(g) + struct.unpack('<i', m.group(g))[0]
    g1, g2, g3, call = rel(1), rel(2), rel(3), rel(4)
    return g1 if g1 == g2 == g3 and call == RELEASE else None


def gen(va, g):
    V, G = full(va), full(g)
    return '\n'.join([
        "// The compiler's atexit destructor of a global tagged slot: bit 0 set means the slot holds a heap pointer (tag",
        '// cleared), otherwise the object lives in the slot itself. Destroys the object, then releases the slot.',
        'struct sub_0000000140069E80_Object', '{', '    virtual void Destroy(int nFlags);', '};', '',
        'union Tagged14005F1C0', '{', '    unsigned char bHeap : 1;', '    unsigned long long nValue;', '};', '',
        'void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0',
        'extern Tagged14005F1C0 g_%s;   // 0x%s' % (G, G), '',
        '// 0x%s' % V, 'void sub_%s()' % V, '{',
        '    sub_0000000140069E80_Object* pObject;',
        '    if (g_%s.nValue & 1)' % G, '    {',
        '        pObject = reinterpret_cast<sub_0000000140069E80_Object*>(g_%s.nValue & ~1ull);' % G,
        '        if (pObject != nullptr)', '        {', '            goto destroy;', '        }', '        return;', '    }',
        '    pObject = reinterpret_cast<sub_0000000140069E80_Object*>(&g_%s);' % G,
        'destroy:', '    pObject->Destroy(0);', '    sub_000000014005F1C0(&g_%s);' % G, '}'])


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
        r = parse(img, v, ln)
        if not r:
            sys.exit('0x%X is not a tagged-slot function' % v)
        print(gen(v, r))
    else:
        sys.exit(__doc__)
