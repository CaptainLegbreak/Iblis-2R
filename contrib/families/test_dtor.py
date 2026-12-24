"""Global buffer frees that test the capacity's sign bit (not owned) and tail-call the allocator's slot 4:

    sub rsp,28h; movabs rax,8000000000000000h; test [cap],rax; jne out; mov [rsp+20h],rbx; mov rbx,[ptr];
    call sub_140B3AC60; mov rdx,rbx; mov rcx,rax; mov r8,[rax]; mov rbx,[rsp+20h]; add rsp,28h; jmp [r8+20h];
    mov rbx,[rsp+20h]; out: add rsp,28h; ret                                                     (72 bytes)

The unreachable rbx restore is in the image too. Written with the early return and the pointer read before the
allocator call (docs/MATCHING_LESSONS.md, 0x141520400).

The 67-byte sibling has no unreachable restore and is the compiler's atexit destructor of a global buffer. It
matches with a local RAII guard like the cmp-dtor family: the guard's destructor holds the test and the free, so
the unreachable restore lands in its separate compiler body and the outer function is 67 bytes (0x141521EF0).

  python contrib/families/test_dtor.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/test_dtor.py gen VA   the candidate source on stdout
  contrib/families/run.sh test_dtor <chat id>   the whole loop

Most of these globals are declared `char g_X[]` by the unit of their dynamic initialiser (e.g. 0x1400484A0), so
match.py reports INCONSISTENT on the pointer global; run.sh then adds an `// iblis: differs` line, and the bytes are
equal. The 72-byte and 67-byte halves are both handled.
"""
import re, struct, sys
from familylib import image, functions, taken, short, full, BASE

TAIL = (rb'\x48\x89\x5c\x24\x20\x48\x8b\x1d(....)\xe8(....)\x48\x8b\xd3\x48\x8b\xc8\x4c\x8b\x00'
        rb'\x48\x8b\x5c\x24\x20\x48\x83\xc4\x28\x49\xff\x60\x20')
PAT72 = re.compile(rb'\x48\x83\xec\x28\x48\xb8\x00\x00\x00\x00\x00\x00\x00\x80\x48\x85\x05(....)\x75\x2c'
                   + TAIL + rb'\x48\x8b\x5c\x24\x20\x48\x83\xc4\x28\xc3\Z', re.S)
PAT67 = re.compile(rb'\x48\x83\xec\x28\x48\xb8\x00\x00\x00\x00\x00\x00\x00\x80\x48\x85\x05(....)\x75\x27'
                   + TAIL + rb'\x48\x83\xc4\x28\xc3\Z', re.S)
GETTER = 0x140B3AC60


def parse(img, va, ln):
    pat = {72: PAT72, 67: PAT67}.get(ln)
    if not pat:
        return None
    m = pat.match(img.read(va - BASE, ln))
    if not m:
        return None
    rel = lambda g: va + m.end(g) + struct.unpack('<i', m.group(g))[0]
    cap, ptr, call = rel(1), rel(2), rel(3)
    return (cap, ptr, ln) if call == GETTER else None


def gen(va, cap, ptr, ln):
    V, C, P = full(va), full(cap), full(ptr)
    head = [
        "// The compiler's atexit destructor of a global buffer: frees the owned memory unless its capacity is marked"
        " not owned.",
        'struct IAllocator_415AEB00', '{',
        '    virtual void Slot0();', '    virtual void Slot1();', '    virtual void Slot2();', '    virtual void Slot3();',
        '    virtual void Free(void* pMemory);', '};',
        'IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60',
        'extern unsigned long long g_%s;   // 0x%s' % (C, C),
        'extern void* g_%s;   // 0x%s' % (P, P), '',
        '// 0x%s' % V, 'void sub_%s()' % V, '{',
    ]
    if ln == 67:
        return '\n'.join(head + [
            '    struct Guard',
            '    {',
            '        ~Guard()',
            '        {',
            '            if (!(g_%s & 0x8000000000000000ull))' % C,
            '            {',
            '                void* pData = g_%s;' % P,
            '                sub_0000000140B3AC60()->Free(pData);',
            '            }',
            '        }',
            '    } tGuard;',
            '}'])
    return '\n'.join(head + [
        '    if (g_%s & 0x8000000000000000ull)' % C, '        return;',
        '    void* pMemory = g_%s;' % P, '    sub_0000000140B3AC60()->Free(pMemory);', '}'])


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
            sys.exit('0x%X is not a test-dtor function' % v)
        print(gen(v, *r))
    else:
        sys.exit(__doc__)
