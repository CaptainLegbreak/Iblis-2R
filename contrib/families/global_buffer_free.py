"""Compiler's atexit destructors of a global buffer:

    sub rsp,28h; cmp qword ptr [g+10h],0; jl out; mov [rsp+20h],rbx; mov rbx,[g]; call sub_140BB4BD0;
    mov rdx,rbx; mov rcx,rax; mov r8,[rax]; mov rbx,[rsp+20h]; add rsp,28h; jmp [r8+20h]; out: add rsp,28h; ret

The function frees the storage through the default allocator (sub_140BB4BD0) when the global buffer's signed
capacity is non-negative. The buffer starts at g, with its capacity at g+0x10.

  python contrib/families/global_buffer_free.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/global_buffer_free.py gen VA   the candidate source on stdout
"""
import json, os, re, sys
import capstone
from familylib import image, functions, taken, short, full, BASE, ROOT

ALLOC = 0x140BB4BD0
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
_reg = None


def registry():
    global _reg
    if _reg is None:
        _reg = json.load(open(os.path.join(ROOT, 'build', 'registry.json')))['data']
    return _reg


def rip(i):
    m = re.search(r'rip ([+-]) (0x[0-9a-f]+)', i.op_str)
    return i.address + i.size + int(m.group(2), 16) * (1 if m.group(1) == '+' else -1)


def parse(img, va, ln):
    if ln != 58:
        return None
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    t = [(i.mnemonic + ' ' + i.op_str).strip() for i in ins]
    want = [
        'sub rsp, 0x28',
        None,
        None,
        'mov qword ptr [rsp + 0x20], rbx',
        None,
        'call 0x%x' % ALLOC,
        'mov rdx, rbx',
        'mov rcx, rax',
        'mov r8, qword ptr [rax]',
        'mov rbx, qword ptr [rsp + 0x20]',
        'add rsp, 0x28',
        'jmp qword ptr [r8 + 0x20]',
        'add rsp, 0x28',
        'ret',
    ]
    if len(ins) != len(want):
        return None
    for n, (i, w) in enumerate(zip(ins, want)):
        if n == 1:
            if not (i.mnemonic == 'cmp' and re.fullmatch(r'qword ptr \[rip [+-] 0x[0-9a-f]+\], 0', i.op_str)):
                return None
        elif n == 2:
            if i.mnemonic != 'jl' or int(i.op_str, 16) != va + 0x35:
                return None
        elif n == 4:
            if not (i.mnemonic == 'mov' and re.fullmatch(r'rbx, qword ptr \[rip [+-] 0x[0-9a-f]+\]', i.op_str)):
                return None
        elif t[n] != w:
            return None
    g1, g2 = rip(ins[4]), rip(ins[1])
    if g2 != g1 + 0x10:
        return None
    return g1, g2


def decl(addr, default):
    e = registry().get('0x%016X' % addr)
    if e and e.get('text'):
        text = e['text']
        if not text.endswith(';'):
            text += ';'
        return text + '   // 0x%016X' % addr
    return default % ('%016X' % addr, '0x%016X' % addr)


def gen(va, g1, g2):
    V, G1, G2 = full(va), full(g1), full(g2)
    existing = any(registry().get('0x%016X' % g) for g in (g1, g2))
    if existing:
        load_ptr = '*reinterpret_cast<void**>(&g_%s)' % G1
        load_cap = '*reinterpret_cast<long long*>(&g_%s)' % G2
    else:
        load_ptr = 'g_%s' % G1
        load_cap = 'g_%s' % G2
    return '\n'.join([
        '// The compiler\'s atexit destructor of a global buffer: frees the storage through the default allocator when',
        '// its capacity is non-negative.',
        'struct IAllocator_415AEB00',
        '{',
        '    virtual void Slot0();',
        '    virtual void Slot1();',
        '    virtual void Slot2();',
        '    virtual void Slot3();',
        '    virtual void Free(void* pMemory);',
        '};',
        'IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0',
        decl(g1, 'extern void* g_%s;   // %s'),
        decl(g2, 'extern long long g_%s;   // %s'),
        '',
        '// 0x%s' % V,
        'void sub_%s()' % V,
        '{',
        '    struct Guard',
        '    {',
        '        ~Guard()',
        '        {',
        '            if (%s >= 0)' % load_cap,
        '            {',
        '                void* pData = %s;' % load_ptr,
        '                sub_0000000140BB4BD0()->Free(pData);',
        '            }',
        '        }',
        '    } tGuard;',
        '}',
    ])


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if ln == 58 and short(v) not in busy and parse(img, v, ln):
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        r = parse(img, v, ln)
        if not r:
            sys.exit('0x%X is not a global buffer destructor of the handled shape' % v)
        print(gen(v, *r))
    else:
        sys.exit(__doc__)
