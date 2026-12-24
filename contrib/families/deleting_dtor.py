"""Scalar deleting destructors with operator delete inlined through the default allocator:

    mov [rsp+8],rbx; push rdi; sub rsp,20h; [lea rax,vtbl; mov [rcx],rax]; mov ebx,edx; mov rdi,rcx; [add rcx,N];
    call ~T; [lea rax,base vtbl; mov [rdi],rax]; test bl,1; je out; <install the default allocator on first use>;
    [test rdi,rdi; je out]; mov rax,[rcx]; mov rdx,rdi; call [rax+20h]; out: mov rbx,[rsp+30h]; mov rax,rdi; ...

The instructions before the test may come in any order; the source stores the vtable, calls the destructor (of the
object or of a member at +N) and stores the base vtable. The allocator globals and types are the verified ones
(0x14005D720). Not every member of the cluster is handled: gen exits 1 for any other shape.

  python contrib/families/deleting_dtor.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/deleting_dtor.py gen VA   the candidate source on stdout
"""
import json, os, re, sys
import capstone
from familylib import image, functions, taken, short, full, BASE, ROOT, names_csv_map

ALLOC, DEFAULT, DEFVTBL = 0x141E3F510, 0x141E3F448, 0x14169B820
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
_reg = None


def registry():
    global _reg
    if _reg is None:
        _reg = json.load(open(os.path.join(ROOT, 'build', 'registry.json')))['functions']
    return _reg


def rip(i):
    return i.address + i.size + int(re.search(r'rip ([+-]) (0x[0-9a-f]+)', i.op_str).group(2), 16) * \
        (1 if '+ ' in i.op_str else -1)


def parse(img, va, ln):
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    t = [(i.mnemonic + ' ' + i.op_str).strip() for i in ins]
    if t[:3] != ['mov qword ptr [rsp + 8], rbx', 'push rdi', 'sub rsp, 0x20']:
        return None
    k = next((n for n, s in enumerate(t) if s == 'test bl, 1'), None)
    if k is None:
        return None
    pre, post = ins[3:k], t[k:]
    vt = base = call = None; off = 0; seen = set(); after = False
    for n, i in enumerate(pre):
        s = t[3 + n]
        if s == 'mov ebx, edx' or s == 'mov rdi, rcx':
            seen.add(s)
        elif i.mnemonic == 'lea' and s.startswith('lea rax, [rip'):
            nxt = t[3 + n + 1:k]
            if after: base = rip(i)
            else: vt = rip(i)
        elif s == 'mov qword ptr [rcx], rax' or s == 'mov qword ptr [rdi], rax':
            pass
        elif re.fullmatch(r'add rcx, (0x[0-9a-f]+|\d+)', s):
            off = int(s.split(', ')[1], 0)
        elif i.mnemonic == 'call' and i.op_str.startswith('0x'):
            call = int(i.op_str, 16); after = True
        else:
            return None
    if seen != {'mov ebx, edx', 'mov rdi, rcx'} or call is None:
        return None
    stores = [s for s in t[3:k] if s.endswith('], rax')]
    if len(stores) != (vt is not None) + (base is not None):
        return None
    # the allocator block
    ri = [i for i in ins[k:] if 'rip' in i.op_str]
    if sorted({rip(i) for i in ri}) != sorted({ALLOC, DEFAULT, DEFVTBL}):
        return None
    tail = [s for s in post if 'rip' not in s]
    want = ['test bl, 1', 'je', 'test rcx, rcx', 'jne', 'mov rax, qword ptr [rcx]', 'mov rdx, rdi',
            'call qword ptr [rax + 0x20]', 'mov rbx, qword ptr [rsp + 0x30]', 'mov rax, rdi', 'add rsp, 0x20',
            'pop rdi', 'ret']
    got = [s.split(' 0x')[0] if s.startswith('j') else s for s in tail if s not in ('test rdi, rdi',)]
    got = [g for n, g in enumerate(got) if not (g == 'je' and n > 2)]
    if got != want:
        return None
    return vt, call, off, base


def gen(va, vt, call, off, base):
    V = full(va)
    lines = ['// A scalar deleting destructor: the destructor, then operator delete through the default allocator'
             ' (inlined).',
             'struct IAllocator', '{', '    virtual void Slot0();', '    virtual void Slot1();', '    virtual void Slot2();',
             '    virtual void Slot3();', '    virtual void Free(void* pMemory);', '};',
             'struct DefaultAllocator', '{', '    const void* pVtbl;', '};',
             'extern const char g_000000014169B820[];   // 0x000000014169B820',
             'extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448',
             'extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510']
    if vt or base:
        lines += ['struct Object', '{', '    const void* pVtbl;', '};']
    T = 'Object' if (vt or base) else 'void'
    for g in (vt, base):
        if g:
            lines.append('extern const char g_%s[];   // 0x%s' % (full(g), full(g)))
    C = full(call)
    entry = registry().get('0x' + C, {})
    proto = entry.get('text')
    ptype = 'void*'
    callee = 'sub_%s' % C
    cname = (entry.get('name') or names_csv_map().get('%016X' % call, '')).split('::')[-1]
    if re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', cname or '') and not cname.startswith('sub_'):
        callee = cname
    if proto:
        m = re.fullmatch(r'void sub_%s\((\w+)\* (?:__restrict )?(\w+)\);' % C, proto)
        if m:
            ptype = m.group(1) + '*'
            if m.group(1) not in ('void', 'char'):
                lines.append('struct %s;' % m.group(1))
            lines.append(proto[:-1].replace('sub_%s' % C, callee, 1) + ';   // 0x%s' % C)
        else:
            lines.append('void %s(void* pObject);   // 0x%s' % (callee, C))
            lines.append('// iblis: differs only the object in rcx is passed here; the other unit gives it four parameters')
    else:
        lines.append('void %s(void* pObject);   // 0x%s' % (callee, C))
    arg = 'pObject' if not off else '(char*)pObject + 0x%X' % off
    if ptype != 'void*':
        arg = 'reinterpret_cast<%s>(%s)' % (ptype, arg)
    lines += ['', '// 0x%s' % V, '%s* sub_%s(%s* pObject, unsigned int nFlags)' % (T, V, T), '{']
    if vt:
        lines.append('    pObject->pVtbl = g_%s;' % full(vt))
    lines.append('    %s(%s);' % (callee, arg))
    if base:
        lines.append('    pObject->pVtbl = g_%s;' % full(base))
    lines += ['    if (nFlags & 1)', '    {', '        IAllocator* pAllocator = g_0000000141E3F510;',
              '        if (!pAllocator)', '        {', '            g_0000000141E3F448.pVtbl = g_000000014169B820;',
              '            pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);',
              '            g_0000000141E3F510 = pAllocator;', '        }', '        if (pObject)',
              '            pAllocator->Free(pObject);', '    }', '    return pObject;', '}']
    return '\n'.join(lines)


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if 80 <= ln <= 130 and short(v) not in busy:
                try:
                    r = parse(img, v, ln)
                except Exception:
                    r = None
                if r:
                    print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        r = parse(img, v, ln)
        if not r:
            sys.exit('0x%X is not a deleting destructor of the handled shape' % v)
        print(gen(v, *r))
    else:
        sys.exit(__doc__)
