"""Allocate-and-construct with the shared null return (229 functions): allocate on the default allocator, construct an
object with a vtable and zeroed members in place, return it (or null when the allocation fails).

    sub rsp,28h; <inline GetAllocator: g_141E3F510 set lazily to &g_141E3F448>; mov rax,[rcx]; mov edx,size;
    lea/mov r8d,align; call [rax+8]; test rax,rax; je null; lea rcx,vtbl; mov [rax],rcx; xor ecx,ecx;
    mov [rax+off],rcx/ecx/cx/cl ...; add rsp,28h; ret
    null: xor ecx,ecx; mov eax,ecx; add rsp,28h; ret

The tail (`xor ecx,ecx; mov eax,ecx`, the object kept in rax) comes from source, not from the matcher:
`return new (GetAllocator()->Allocate(N, A)) T;` with a noexcept placement operator new and an inline constructor
that stores in the original order, AND at least one member written as single bytes. With every member a dword or
qword, MSVC keeps the object in rcx and adds `mov rax,rcx`. The verifier ruled the byte form true to source (most
likely a bool or flag bytes Blizzard declared). Verified on 0x1411A3210, 0x1411492E0, 0x1411511A0, 0x14119CC30,
0x1411FD260, 0x1406E78A0, 0x1406AE590, 0x14118A1F0.

Forms, tried in order by `try` (a store is a zeroing `mov [rax+off],reg`):
  a  dword stores and unaligned qword stores written as unsigned char members (0x1411A3210, 0x1406E78A0)
  b  dword stores as unsigned char members, unaligned qwords as two unsigned ints (0x1411FD260)
  c  every store a qword: the last one is unsigned char[8], cleared in a loop (0x1406AE590)
  e  only the lowest dword as unsigned chars, the other dwords and unaligned qwords as unsigned ints, so the bytes do
     not merge with a neighbouring word store (0x1406E1440)
  d  every store a qword: the last one is four unsigned chars and an unsigned int (0x141138400, a 0x20-byte object)
  h  qword stores as two unsigned ints, dword stores as unsigned char members (0x14120B960)
Word and byte stores keep their own width (a real byte member already gives the tail: 0x14118A1F0).

  python contrib/families/alloc_null.py scan              open VAs, one per line (for grind.py --list)
  python contrib/families/alloc_null.py gen VA [a|b|c|d|e|f|g|h]    the candidate source on stdout (default: first form that fits)
  python contrib/families/alloc_null.py forms VA          the forms that fit, in the order to try them
"""
import os, re, subprocess, sys
from familylib import image, functions, taken, short, full, BASE
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

HEAD = bytes.fromhex('4883ec28488b0d')
TAIL = bytes.fromhex('33c98bc14883c428c3')
ALLOC = 0x141E3F510
WIDTH = {'qword': 8, 'dword': 4, 'word': 2, 'byte': 1}
TYPE = {8: 'unsigned long long', 4: 'unsigned int', 2: 'unsigned short', 1: 'unsigned char'}


def parse(img, va, ln):
    if not 40 <= ln <= 400:
        return None
    b = img.read(va - BASE, ln)
    if not (b.startswith(HEAD) and b.endswith(TAIL) and bytes.fromhex('ff50084885c074') in b):
        return None
    ins = list(Cs(CS_ARCH_X86, CS_MODE_64).disasm(b, va))
    if not ins or ins[1].op_str != 'rcx, qword ptr [rip + 0x%x]' % (ALLOC - ins[2].address):
        return None
    size = align = vtbl = None
    stores, after = [], False
    for i in ins:
        t = '%s %s' % (i.mnemonic, i.op_str)
        if not after:
            m = re.match(r'mov edx, (0x[0-9a-f]+|\d+)$', t)
            if m:
                size = int(m.group(1), 0)
            m = re.match(r'lea r8d, \[rdx - (0x[0-9a-f]+|\d+)\]$', t)
            if m and size:
                align = size - int(m.group(1), 0)
            m = re.match(r'mov r8d, (0x[0-9a-f]+|\d+)$', t)
            if m:
                align = int(m.group(1), 0)
            if t.startswith('je '):
                after = True
            continue
        m = re.match(r'lea rcx, \[rip \+ (0x[0-9a-f]+)\]$', t)
        if m:
            vtbl = i.address + i.size + int(m.group(1), 16)
            continue
        if t == 'xor ecx, ecx':
            continue
        m = re.match(r'mov (qword|dword|word|byte) ptr \[rax(?: \+ (0x[0-9a-f]+|\d+))?\], (rcx|ecx|cx|cl)$', t)
        if m:
            stores.append((int(m.group(2) or '0', 0), WIDTH[m.group(1)]))
            continue
        if t.startswith('add rsp'):
            break
        return None
    if not (size and align and vtbl) or (0, 8) not in stores:
        return None
    zeros = [s for s in stores if s != (0, 8)]
    offs = sorted(o for o, _ in zeros)
    if not zeros or len(set(offs)) != len(offs) or max(o + w for o, w in zeros) > size:
        return None
    return dict(size=size, align=align, vtbl=vtbl, stores=zeros)


def forms(p):
    wide = [w for o, w in p['stores'] if w in (4,) or (w == 8 and o % 8)]
    if wide:
        f = ['a']
        if any(w == 8 and o % 8 for o, w in p['stores']) and any(w == 4 for o, w in p['stores']):
            f.append('b')
        if sum(1 for o, w in p['stores'] if w == 4) > 1:
            f.append('e')
        f += ['f', 'g', 'h']
        return f
    if all(w == 8 for o, w in p['stores']):
        return ['c', 'd']
    return ['a']   # a real word or byte member: written as is


def vtbl_decl(T):
    """The verified tree's own declaration of the vtable global, when it has one (else char[])."""
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    pat = r'^extern [A-Za-z_][A-Za-z0-9_ ]*\*? ?g_%s\[\];' % T
    try:
        out = subprocess.run(['git', '-C', root, 'grep', '-hE', pat, '--', 'queue/matched'],
                             capture_output=True, text=True).stdout.split('\n')
    except OSError:
        out = []
    for line in out:
        m = re.match(r'extern (const )?(void\*|char) ?g_%s\[\];' % T, line)
        if m:
            return 'extern %s%s g_%s[];   // 0x%s' % (m.group(1) or '', m.group(2), T, T)
    return 'extern char g_%s[];   // 0x%s' % (T, T)


def gen(va, p, form):
    V, S = full(va), short(va)
    T = full(p['vtbl'])
    last = max(p['stores'], key=lambda s: s[0])
    first_store = min(p['stores'])
    members, body = {}, []
    for o, w in p['stores']:
        if form == 'h' and w == 8:
            members[o] = (w, '    unsigned int n%02X, n%02X;   // 0x%02X' % (o, o + 4, o))
            body += ['        n%02X = 0;' % o, '        n%02X = 0;' % (o + 4)]
            continue
        if form == 'h' and w == 4:
            names = ['n%02X' % (o + k) for k in range(w)]
            members[o] = (w, '    unsigned char %s;   // 0x%02X' % (', '.join(names), o))
            body += ['        %s = 0;' % n for n in names]
            continue
        if form == 'g' and (o, w) == first_store and w > 1:
            names = ['n%02X' % (o + k) for k in range(w)]
            members[o] = (w, '    unsigned char %s;   // 0x%02X' % (', '.join(names), o))
            body += ['        %s = 0;' % n for n in names]
        elif form == 'c' and (o, w) == last:
            members[o] = (w, '    unsigned char n%02X[8];   // 0x%02X' % (o, o))
            body += ['        for (int i = 0; i < 8; ++i)', '            n%02X[i] = 0;' % o]
        elif form == 'd' and (o, w) == last:
            names = ['n%02X' % (o + k) for k in range(4)]
            members[o] = (w, '    unsigned char %s;   // 0x%02X\n    unsigned int n%02X;' % (', '.join(names), o, o + 4))
            body += ['        %s = 0;' % n for n in names] + ['        n%02X = 0;' % (o + 4)]
        elif form == 'e' and w == 4 and o != min(x for x, y in p['stores'] if y == 4):
            members[o] = (w, '    unsigned int n%02X;   // 0x%02X' % (o, o))
            body.append('        n%02X = 0;' % o)
        elif form == 'e' and w == 8 and o % 8:
            members[o] = (w, '    unsigned int n%02X, n%02X;   // 0x%02X' % (o, o + 4, o))
            body += ['        n%02X = 0;' % o, '        n%02X = 0;' % (o + 4)]
        elif (w == 4 and form in 'abe') or (w == 8 and o % 8 and form == 'a'):
            names = ['n%02X' % (o + k) for k in range(w)]
            members[o] = (w, '    unsigned char %s;   // 0x%02X' % (', '.join(names), o))
            body += ['        %s = 0;' % n for n in names]
        elif w == 8 and o % 8:
            members[o] = (w, '    unsigned int n%02X, n%02X;   // 0x%02X' % (o, o + 4, o))
            body += ['        n%02X = 0;' % o, '        n%02X = 0;' % (o + 4)]
        else:
            members[o] = (w, '    %s n%02X;   // 0x%02X' % (TYPE[w], o, o))
            body.append('        n%02X = 0;' % o)
    decl, cur = ['    const void* pVtbl;   // 0x00'], 8
    for o in sorted(members):
        if o > cur:
            decl.append('    char pad%02X[0x%X];' % (cur, o - cur))
        decl.append(members[o][1])
        cur = o + members[o][0]
    if cur < p['size']:
        decl.append('    char pad%02X[0x%X];' % (cur, p['size'] - cur))
    return '\n'.join([
        'struct IAllocator', '{', '    virtual void Slot0();',
        '    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);',
        '    virtual void Slot2();', '    virtual void Slot3();', '    virtual void Free(void* pMemory);', '};',
        'struct DefaultAllocator', '{', '    const void* pVtbl;', '};',
        'extern const char g_000000014169B820[];   // 0x000000014169B820',
        'extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448',
        'extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510',
        vtbl_decl(T), '',
        '// Installs the default allocator on first use.', 'inline IAllocator* GetAllocator()', '{',
        '    if (!g_0000000141E3F510)', '    {', '        g_0000000141E3F448.pVtbl = g_000000014169B820;',
        '        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);', '    }',
        '    return g_0000000141E3F510;', '}', '',
        'struct Object_%s' % S, '{'] + decl + ['', '    Object_%s()' % S, '    {',
        '        pVtbl = g_%s;' % T] + body + ['    }', '};', '',
        'inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }', '',
        '// Allocates the object on the default allocator and constructs it in place; null when the allocation fails.',
        '// 0x%s' % V, 'Object_%s* sub_%s()' % (S, V), '{',
        '    return new (GetAllocator()->Allocate(0x%X, 0x%X)) Object_%s;' % (p['size'], p['align'], S), '}'])


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if short(v) not in busy and parse(img, v, ln):
                print('0x%X' % v)
    elif sys.argv[1:2] in (['gen'], ['forms']):
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        p = parse(img, v, ln)
        if not p:
            sys.exit('0x%X is not in the alloc-and-construct null-return family' % v)
        if sys.argv[1] == 'forms':
            print(' '.join(forms(p)))
        else:
            print(gen(v, p, sys.argv[3] if len(sys.argv) > 3 else forms(p)[0]))
    else:
        sys.exit(__doc__)
