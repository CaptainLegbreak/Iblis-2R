"""Allocate-and-construct wrappers that call the allocation hook global when it is set, else the default allocator:

    sub rsp,28h; mov rax,[g_141CF8060]; xor r8d,r8d; mov ecx,size; lea edx,[r8+8]; test rax,rax;
    je default; call rax; jmp after; default: call sub_140771E50; after: test rax,rax; je null;
    mov rcx,rax; add rsp,28h; jmp ctor; null: add rsp,28h; ret

Source form (already verified at 0x140E7C830): the hook calls (size, align, flags), the default is
sub_140771E50 with the same arguments, and the successful object goes to the constructor.

  python contrib/families/alloc_hook.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/alloc_hook.py gen VA   the candidate source on stdout
"""
import re, sys
import capstone
from familylib import image, functions, taken, short, full, BASE

HOOK = 0x141CF8060
DEFAULT = 0x140771E50
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)


def rip(i):
    m = re.search(r'rip ([+-]) (0x[0-9a-f]+)', i.op_str)
    return i.address + i.size + int(m.group(2), 16) * (1 if m.group(1) == '+' else -1)


def parse(img, va, ln):
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    if len(ins) != 17:
        return None
    t = [(i.mnemonic + ' ' + i.op_str).strip() for i in ins]
    if t[0] != 'sub rsp, 0x28' or t[2] != 'xor r8d, r8d' or t[4] != 'lea edx, [r8 + 8]':
        return None
    if t[5] != 'test rax, rax' or t[7] != 'call rax' or t[10] != 'test rax, rax':
        return None
    if t[12] != 'mov rcx, rax' or t[13] != 'add rsp, 0x28' or t[15] != 'add rsp, 0x28' or t[16] != 'ret':
        return None
    if not (t[1].startswith('mov rax, qword ptr [rip') and rip(ins[1]) == HOOK):
        return None
    m = re.fullmatch(r'mov ecx, (0x[0-9a-f]+|\d+)', t[3])
    if not m:
        return None
    size = int(m.group(1), 0)
    if not (t[6].startswith('je ') and t[8].startswith('jmp ') and t[9].startswith('call ')
            and t[11].startswith('je ') and t[14].startswith('jmp ')):
        return None
    if int(ins[6].op_str, 16) != ins[9].address or int(ins[8].op_str, 16) != ins[10].address:
        return None
    if int(ins[9].op_str, 16) != DEFAULT or int(ins[11].op_str, 16) != ins[15].address:
        return None
    return size, int(ins[14].op_str, 16)


def gen(va, size, ctor):
    V, C = full(va), full(ctor)
    return '\n'.join([
        '// Allocates an object through the allocation hook, or the default allocator when none is set, and constructs it.',
        'typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);',
        '',
        'extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060',
        'void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50',
        'void* sub_%s(void* pObject);   // 0x%s' % (C, C),
        '// iblis: differs the constructor is called here only through this pointer-argument ABI',
        '',
        '// 0x%s' % V,
        'void* sub_%s()' % V,
        '{',
        '    void* pObject;',
        '    if (g_0000000141CF8060)',
        '        pObject = g_0000000141CF8060(0x%x, 8, 0);' % size,
        '    else',
        '        pObject = sub_0000000140771E50(0x%x, 8, 0);' % size,
        '    if (pObject)',
        '        return sub_%s(pObject);' % C,
        '    return nullptr;',
        '}'])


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
            sys.exit('0x%X is not an allocation hook wrapper of the handled shape' % v)
        print(gen(v, *r))
    else:
        sys.exit(__doc__)
