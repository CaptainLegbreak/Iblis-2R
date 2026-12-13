"""Type ids: a function-local static that takes the next number from a shared counter the first time it is read.

    sub rsp,28h; <TLS guard read>; cmp [$TSS0],eax; jle; <_Init_thread_header>; mov eax,[counter]; ...; inc eax;
    mov [counter],eax; <_Init_thread_footer>; mov eax,[s_nId]; add rsp,28h; ret          (96 bytes)

The retail build's profile-guided layout of the guard is reproduced by match.py (tools/pgo.py).

  python contrib/families/type_id.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/type_id.py gen VA   the candidate source on stdout
"""
import re, struct, sys
from familylib import image, functions, taken, short, full, BASE

SHAPE = re.compile(rb'\x48\x83\xec\x28\x65\x48\x8b\x04\x25\x58\x00\x00\x00\xba....\x48\x8b\x08\x8b\x04\x0a'
                   rb'\x39\x05(....)\x7e\x35\x48\x8d\x0d....\xe8....\x83\x3d....\xff\x75\x20'
                   rb'\x8b\x05(....)\x48\x8d\x0d....\x89\x05(....)\xff\xc0\x89\x05(....)\xe8....'
                   rb'\x8b\x05(....)\x48\x83\xc4\x28\xc3\Z', re.S)


def parse(img, va, ln):
    if ln != 96:
        return None
    m = SHAPE.match(img.read(va - BASE, ln))
    if not m:
        return None
    rel = lambda g, end: va + end + struct.unpack('<i', m.group(g))[0]
    counter, counter2 = rel(2, m.end(2)), rel(4, m.end(4))
    store, load = rel(3, m.end(3)), rel(5, m.end(5))
    return counter if counter == counter2 and store == load else None


def gen(va, counter):
    V, C = full(va), full(counter)
    return '\n'.join([
        '// A type id: the first call takes the next number from the shared counter.',
        'extern int g_%s;   // 0x%s' % (C, C), '',
        '// 0x%s' % V, 'int sub_%s()' % V, '{',
        '    static int s_nId = g_%s++;' % C, '    return s_nId;', '}'])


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
        c = parse(img, v, ln)
        if not c:
            sys.exit('0x%X is not a type-id function' % v)
        print(gen(v, c))
    else:
        sys.exit(__doc__)
