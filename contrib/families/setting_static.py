"""Setting singletons: a function-local static Setting built by the shared Setting constructor (0x1400A3CB0) from a
name and an on-change callable (passed by value, so the constructor destroys it), destroyed at exit (0x1400A3DB0).
After the guard, every call stores a flag word at +0x30, sets two optional ints (+0x34 min, +0x3C max) and assigns
a range validator callable ({lo, hi} captured) at +0xC8 through Function::operator= (0x1407D6AF0); returns it.

    push rbx; sub rsp,50h; <TLS guard>; jle; <_Init_thread_header>; lea rax,onchange; mov rcx,rbx; lea r8,[rsp+20h];
    mov [rsp+20h],rax; lea rdx,"Name"; call 1400A3CB0; lea rcx,dtor; call atexit; <_Init_thread_footer>;
    s+30h = flag; s+34h = lo (optional); s+3Ch = hi (optional); s+0C8h = Function(validator, {lo, hi}); return s
                                                                                                   (279 to 284 bytes)
Two shorter forms share the object: nothing after the guard (140 bytes), or only the flag word stored (135 bytes).
The retail build's profile-guided layout of the guard is reproduced by match.py (tools/pgo.py).

  python contrib/families/setting_static.py scan     open VAs, one per line (for grind.py --list)
  python contrib/families/setting_static.py gen VA   the candidate source on stdout
"""
import re, struct, sys
from familylib import image, functions, taken, short, full, BASE
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

CTOR, DTOR, ASSIGN, FREE, MOVE = 0x1400A3CB0, 0x1400A3DB0, 0x1407D6AF0, 0x14005F1C0, 0x1400781C0
ATEXIT, HEADER, FOOTER = 0x14156E12C, 0x14156E2CC, 0x14156E26C
md = Cs(CS_ARCH_X86, CS_MODE_64)

# the instruction sequence, with rip targets, branch targets and the five values abstracted away
SHAPE = '''push rbx|sub rsp, 0x50|mov rax, qword ptr gs:[0x58]|lea rbx, R|mov edx, 0x18|mov rcx, qword ptr [rax]
mov eax, dword ptr [rdx + rcx]|cmp dword ptr R, eax|jle J|lea rcx, R|call HEADER|cmp dword ptr R, -1|jne J
lea rax, R|mov rcx, rbx|lea r8, [rsp + 0x20]|mov qword ptr [rsp + 0x20], rax|lea rdx, R|call CTOR|lea rcx, R
call ATEXIT|lea rcx, R|call FOOTER|*'''


def norm(i):
    op = re.sub(r'\[rip \+ 0x[0-9a-f]+\]', 'R', i.op_str)
    if i.mnemonic == 'call' and op.startswith('0x'):
        op = {CTOR: 'CTOR', ATEXIT: 'ATEXIT', HEADER: 'HEADER', FOOTER: 'FOOTER', ASSIGN: 'ASSIGN',
              FREE: 'FREE', MOVE: 'MOVE'}.get(int(op, 16), op)
    elif i.mnemonic.startswith('j') and op.startswith('0x'):
        op = 'J'
    return (i.mnemonic + ' ' + op).strip()



def target(i):
    """The rip-relative address an instruction refers to."""
    for o in i.operands:
        if o.type == 3 and o.mem.base == 41:   # X86_OP_MEM, X86_REG_RIP
            return i.address + i.size + o.mem.disp
    return None

APPLY = ['mov rcx, qword ptr [rsp + 0x20]', 'test cl, 1', 'je J', 'and rcx, 0xfffffffffffffffe', 'je J', 'jmp J',
         'lea rcx, [rsp + 0x20]', 'mov rax, qword ptr [rcx]', 'xor edx, edx', 'call qword ptr [rax]',
         'lea rcx, [rsp + 0x20]', 'call FREE', 'test byte ptr R, 1', 'lea rax, R', 'mov qword ptr [rsp + 0x28], rax',
         'lea rax, R', 'mov qword ptr [rsp + 0x20], rax', 'je J', 'mov rcx, qword ptr R',
         'and rcx, 0xfffffffffffffffe', 'je J', 'jmp J', 'lea rcx, R', 'mov rax, qword ptr [rcx]', 'xor edx, edx',
         'call qword ptr [rax]', 'lea rcx, R', 'call FREE', 'lea rdx, [rsp + 0x20]', 'lea rcx, R', 'call MOVE',
         'mov rcx, qword ptr [rsp + 0x20]', 'test cl, 1', 'je J', 'and rcx, 0xfffffffffffffffe', 'jne J',
         'mov rax, rbx', 'add rsp, 0x50', 'pop rbx', 'ret', 'lea rcx, [rsp + 0x20]', 'mov rax, qword ptr [rcx]',
         'xor edx, edx', 'call qword ptr [rax]', 'lea rcx, [rsp + 0x20]', 'call FREE', 'mov rax, rbx',
         'add rsp, 0x50', 'pop rbx', 'ret']


def parse(img, va, ln):
    if ln < 200:
        return parse_short(img, va, ln)
    if ln == 438:
        return parse_handlers(img, va, ln)
    if not 270 <= ln <= 420:
        return None
    md.detail = True
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    if sum(i.size for i in ins) != ln:
        return None
    head = [l.strip() for l in SHAPE.replace('\n', '|').split('|')][:-1]
    if [norm(i) for i in ins[:len(head)]] != head:
        return None
    s = target(ins[3])
    onchange, name, dtor = target(ins[13]), target(ins[17]), target(ins[19])
    # the exit-time destructor: lea rcx, s; jmp 1400A3DB0
    d = img.read(dtor - BASE, 12)
    if d[:3] != b'\x48\x8d\x0d' or d[7] != 0xe9:
        return None
    if dtor + 7 + struct.unpack('<i', d[3:7])[0] != s or dtor + 12 + struct.unpack('<i', d[8:12])[0] != DTOR:
        return None
    # then the flag word and the two optional ints, in whatever order the scheduler left them; eax holds 0
    tail = ins[len(head):]
    zero = False
    if norm(tail[0]) == 'xor eax, eax':
        zero, tail = True, tail[1:]
    val, seen = {}, []
    k = 0
    while k < len(tail) and '[rsp + 0x60]' not in tail[k].op_str:
        i = tail[k]; k += 1
        if i.mnemonic == 'jne':
            continue
        src = i.op_str.split(', ')[-1]
        if src in ('eax', 'al'):
            if not zero:
                return None
            v = 0
        elif re.fullmatch(r'-?(0x[0-9a-f]+|[0-9]+)', src):
            v = int(src, 0)
        else:
            return None
        a = target(i)
        if i.mnemonic == 'mov' and i.op_str.startswith('dword') and a in (s + 0x30, s + 0x34, s + 0x3C):
            val[{s + 0x30: 'flag', s + 0x34: 'lo', s + 0x3C: 'hi'}[a]] = v
        elif i.mnemonic in ('mov', 'cmp') and i.op_str.startswith('byte') and a in (s + 0x38, s + 0x40):
            if v != (1 if i.mnemonic == 'mov' else 0):
                return None
            seen.append((i.mnemonic, a))
        else:
            return None
    if len(val) != 3 or sorted(seen) != sorted([('cmp', s + 0x38), ('mov', s + 0x38), ('cmp', s + 0x40),
                                                 ('mov', s + 0x40)]):
        return None
    rest = [norm(i) for i in tail[k:]]
    exp = ['mov dword ptr [rsp + 0x60], *', 'lea rdx, [rsp + 0x20]', 'mov dword ptr [rsp + 0x64], *', 'lea rcx, R',
           'mov rax, qword ptr [rsp + 0x60]', 'mov qword ptr [rsp + 0x28], rax', 'lea rax, R',
           'mov qword ptr [rsp + 0x20], rax', 'call ASSIGN', 'mov rcx, qword ptr [rsp + 0x20]', 'test cl, 1', 'je J',
           'and rcx, 0xfffffffffffffffe', 'jne J', 'mov rax, rbx', 'add rsp, 0x50', 'pop rbx', 'ret',
           'lea rcx, [rsp + 0x20]', 'mov rax, qword ptr [rcx]', 'xor edx, edx', 'call qword ptr [rax]',
           'lea rcx, [rsp + 0x20]', 'call FREE', 'mov rax, rbx', 'add rsp, 0x50', 'pop rbx', 'ret']
    apply = None
    if len(rest) == 9 + len(APPLY) and all(g == e for g, e in zip(rest[9:], APPLY)):
        # a second callable assigned in place after the validator
        u = tail[k + 9:]
        apply = dict(member=target(u[29]), code=target(u[13]), vtbl=target(u[15]))
        if any(target(u[n]) != apply['member'] for n in (12, 18, 22, 26)):
            return None
        if not 0xF0 <= apply['member'] - s < 0x1000 or (apply['member'] - s) % 8:
            return None
        apply['member'] -= s
        rest, exp = rest[:9], exp[:9]
    if len(rest) != len(exp):
        return None
    for got, e in zip(rest, exp):
        if e.endswith('*'):
            if not got.startswith(e[:-1]):
                return None
        elif got != e:
            return None
    t = tail[k:]
    r = [t[0].op_str.split(', ')[-1], t[2].op_str.split(', ')[-1]]
    if 'eax' in r and not zero:
        return None
    rlo, rhi = [0 if x == 'eax' else int(x, 0) for x in r]
    if target(t[3]) != s + 0xC8 or (rlo, rhi) != (val['lo'], val['hi']):
        return None
    for v in val.values():
        if v >= 0x80000000:
            return None
    nm = img.cstr(name - BASE)
    if not nm or any(ord(c) < 0x20 or ord(c) > 0x7e for c in nm):
        return None
    return dict(form='full', s=s, name=nm, onchange=onchange, validator=target(t[6]), apply=apply, **val)


# The two shorter forms: nothing after the guard (bare), or only the flag word stored (flag).
BARE = ['push rbx', 'sub rsp, 0x50', 'mov rax, qword ptr gs:[0x58]', 'mov edx, 0x18', 'mov rcx, qword ptr [rax]',
        'mov eax, dword ptr [rdx + rcx]', 'cmp dword ptr R, eax', 'jle J', 'lea rcx, R', 'call HEADER',
        'cmp dword ptr R, -1', 'jne J', 'lea rax, R', 'lea rbx, R', 'mov qword ptr [rsp + 0x20], rax', 'mov rcx, rbx',
        'lea r8, [rsp + 0x20]', 'lea rdx, R', 'call CTOR', 'lea rcx, R', 'call ATEXIT', 'lea rcx, R', 'call FOOTER',
        'mov rax, rbx', 'add rsp, 0x50', 'pop rbx', 'ret', 'lea rax, R', 'add rsp, 0x50', 'pop rbx', 'ret']
FLAG = ['sub rsp, 0x58', 'mov rax, qword ptr gs:[0x58]', 'mov edx, 0x18', 'mov rcx, qword ptr [rax]',
        'mov eax, dword ptr [rdx + rcx]', 'cmp dword ptr R, eax', 'jle J', 'lea rcx, R', 'call HEADER',
        'cmp dword ptr R, -1', 'jne J', 'lea rdx, R', 'mov qword ptr [rsp + 0x20], rdx', 'lea r8, [rsp + 0x20]',
        'lea rdx, R', 'lea rcx, R', 'call CTOR', 'lea rcx, R', 'call ATEXIT', 'lea rcx, R', 'call FOOTER',
        'mov dword ptr R, *', 'lea rax, R', 'add rsp, 0x58', 'ret']


def exit_thunk_ok(img, dtor, s):
    d = img.read(dtor - BASE, 12)
    return (d[:3] == b'\x48\x8d\x0d' and d[7] == 0xe9 and dtor + 7 + struct.unpack('<i', d[3:7])[0] == s
            and dtor + 12 + struct.unpack('<i', d[8:12])[0] == DTOR)


def parse_short(img, va, ln):
    md.detail = True
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    if sum(i.size for i in ins) != ln:
        return None
    got = [norm(i) for i in ins]
    for form, ref in (('bare', BARE), ('flag', FLAG)):
        if len(got) == len(ref) and all(g == r or (r.endswith('*') and g.startswith(r[:-1])) for g, r in zip(got, ref)):
            break
    else:
        return None
    if form == 'bare':
        s, onchange, name, dtor = target(ins[13]), target(ins[12]), target(ins[17]), target(ins[19])
        if target(ins[27]) != s:
            return None
        p = dict(form=form)
    else:
        s, onchange, name, dtor = target(ins[15]), target(ins[11]), target(ins[14]), target(ins[17])
        if target(ins[22]) != s or target(ins[21]) != s + 0x30:
            return None
        flag = int(ins[21].op_str.split(', ')[-1], 0)
        if flag >= 0x80000000:
            return None
        p = dict(form=form, flag=flag)
    if not exit_thunk_ok(img, dtor, s):
        return None
    nm = img.cstr(name - BASE)
    if not nm or any(ord(c) < 0x20 or ord(c) > 0x7e for c in nm):
        return None
    p.update(s=s, name=nm, onchange=onchange)
    return p


def code_decl(va):
    """The declaration of a captured function: its prototype from the tree where a unit defines it."""
    import os
    from familylib import ROOT
    F = full(va)
    for sub in ('matched', 'submitted'):
        path = os.path.join(ROOT, 'queue', sub, short(va), 'candidate.cpp')
        if os.path.exists(path):
            lines = open(path).read().split('\n')
            for n, l in enumerate(lines[:-1]):
                if l.strip() == '// 0x%s' % F:
                    m = re.fullmatch(r'(\w[\w ]*?) ?(sub_%s)\((void)?\)' % F, lines[n + 1].strip())
                    if m:
                        return '%s %s();   // 0x%s' % (m.group(1), m.group(2), F)
    return 'void sub_%s();   // 0x%s' % (F, F)


def apply_struct(V):
    return [
        'inline void* operator new(unsigned long long, void* pPlace) { return pPlace; }', '',
        '// A second callable kind, move-constructed in place (0x1400781C0) when assigned.',
        'struct Callable2_%s' % V, '{', '    virtual void Destroy(bool bFree) = 0;', '};',
        'struct Function2_%s' % V, '{', '    unsigned long long nWord;', '    unsigned long long nCapture;',
        '    unsigned long long n10, n18, n20;',
        '    Function2_%s(const void* pVtbl, unsigned long long nCaptured)' % V,
        '    {', '        nCapture = nCaptured;', '        nWord = (unsigned long long)pVtbl;', '    }',
        '    Function2_%s(Function2_%s&& tOther);   // 0x00000001400781C0' % (V, V),
        '    ~Function2_%s()' % V, '    {',
        '        Callable2_%s* pTarget = (nWord & 1) ? (Callable2_%s*)(nWord & ~1ull) : (Callable2_%s*)this;' % (V, V, V),
        '        if (pTarget)', '        {', '            pTarget->Destroy(false);',
        '            sub_000000014005F1C0((Tagged14005F1C0*)this);', '        }', '    }',
        '    Function2_%s& operator=(Function2_%s&& tOther)' % (V, V), '    {', '        this->~Function2_%s();' % V,
        '        new (this) Function2_%s((Function2_%s&&)tOther);' % (V, V), '        return *this;', '    }',
        '};', '']


# Settings that also take two handlers by value through an inline helper (438 bytes).
HANDLERS = ['push rbx', 'sub rsp, 0x70', 'mov rax, qword ptr gs:[0x58]', 'lea rbx, R', 'mov edx, 0x18',
            'mov rcx, qword ptr [rax]', 'mov eax, dword ptr [rdx + rcx]', 'cmp dword ptr R, eax', 'jle J', 'lea rcx, R',
            'call HEADER', 'cmp dword ptr R, -1', 'jne J', 'lea rax, R', 'mov rcx, rbx', 'lea r8, [rsp + 0x48]',
            'mov qword ptr [rsp + 0x48], rax', 'lea rdx, R', 'call CTOR', 'lea rcx, R', 'call ATEXIT', 'lea rcx, R',
            'call FOOTER', 'cmp byte ptr R, 0', 'jne J', 'mov byte ptr R, 1', 'cmp byte ptr R, 0', 'jne J',
            'mov byte ptr R, 1', 'mov dword ptr [rsp + 0x80], *', 'lea rdx, [rsp + 0x20]',
            'mov dword ptr [rsp + 0x84], *', 'lea rcx, R', 'mov rax, qword ptr [rsp + 0x80]',
            'mov qword ptr [rsp + 0x28], rax', 'lea rax, R', 'mov qword ptr [rsp + 0x20], rax', 'call ASSIGN',
            'mov rcx, qword ptr [rsp + 0x20]', 'test cl, 1', 'je J', 'and rcx, 0xfffffffffffffffe', 'je J', 'jmp J',
            'lea rcx, [rsp + 0x20]', 'mov rax, qword ptr [rcx]', 'xor edx, edx', 'call qword ptr [rax]',
            'lea rcx, [rsp + 0x20]', 'call FREE', 'lea rax, R', 'mov qword ptr [rsp + 0x48], rax',
            'lea rdx, [rsp + 0x20]', 'lea rax, R', 'lea rcx, R', 'mov qword ptr [rsp + 0x20], rax', 'call ASSIGN',
            'lea rdx, [rsp + 0x48]', 'lea rcx, R', 'call ASSIGN', 'mov rcx, qword ptr [rsp + 0x20]', 'test cl, 1',
            'je J', 'and rcx, 0xfffffffffffffffe', 'je J', 'jmp J', 'lea rcx, [rsp + 0x20]',
            'mov rax, qword ptr [rcx]', 'xor edx, edx', 'call qword ptr [rax]', 'lea rcx, [rsp + 0x20]', 'call FREE',
            'mov rcx, qword ptr [rsp + 0x48]', 'test cl, 1', 'je J', 'and rcx, 0xfffffffffffffffe', 'jne J',
            'mov rax, rbx', 'add rsp, 0x70', 'pop rbx', 'ret', 'lea rcx, [rsp + 0x48]', 'mov rax, qword ptr [rcx]',
            'xor edx, edx', 'call qword ptr [rax]', 'lea rcx, [rsp + 0x48]', 'call FREE', 'mov rax, rbx',
            'add rsp, 0x70', 'pop rbx', 'ret']


def parse_handlers(img, va, ln):
    md.detail = True
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    if sum(i.size for i in ins) != ln:
        return None
    stores = [i for i in ins if norm(i).startswith('mov dword ptr R, ')]
    rest = [i for i in ins if not norm(i).startswith('mov dword ptr R, ')]
    got = [norm(i) for i in rest]
    if len(got) != len(HANDLERS) or not all(g == r or (r.endswith('*') and g.startswith(r[:-1]))
                                            for g, r in zip(got, HANDLERS)):
        return None
    s = target(rest[3])
    val = {}
    for i in stores:
        slot = {s + 0x30: 'flag', s + 0x34: 'lo', s + 0x3C: 'hi'}.get(target(i))
        src = i.op_str.split(', ')[-1]
        if slot is None or slot in val or not re.fullmatch(r'0x[0-9a-f]+|[0-9]+', src):
            return None
        val[slot] = int(src, 0)
    if len(val) != 3 or any(v >= 0x80000000 for v in val.values()):
        return None
    r = [int(rest[n].op_str.split(', ')[-1], 0) for n in (29, 31)]
    if r != [val['lo'], val['hi']] or target(rest[32]) != s + 0xC8:
        return None
    if target(rest[54]) != s + 0xF0 or target(rest[58]) != s + 0x118:
        return None
    onchange, name, dtor = target(rest[13]), target(rest[17]), target(rest[19])
    if not exit_thunk_ok(img, dtor, s):
        return None
    nm = img.cstr(name - BASE)
    if not nm or any(ord(c) < 0x20 or ord(c) > 0x7e for c in nm):
        return None
    late = next(i for i in stores if target(i) == s + 0x30).address > rest[29].address
    return dict(form='handlers', s=s, name=nm, onchange=onchange, validator=target(rest[35]),
                reset=target(rest[50]), set=target(rest[53]), late=late, **val)


def literal(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"').replace('?', '\\?') + '"'


def gen(va, p):
    V = full(va)
    O = full(p['onchange'])
    return '\n'.join([
        '// iblis: std:c++17',
        ('// The "%s" setting: built on first use, then its range (%d to %d) and range validator set on every call.'
         % (p['name'], p['lo'], p['hi']) if p['form'] in ('full', 'handlers') else '// The "%s" setting, built on first use.' % p['name']),
        'struct Callable_%s' % V, '{', '    virtual void Destroy(bool bFree) = 0;', '};', '',
        'union Tagged14005F1C0', '{', '    unsigned char bHeap : 1;', '    unsigned long long nValue;', '};',
        'void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0', '',
        '// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.',
        'struct Function_%s' % V, '{',
        '    unsigned long long nWord;', '    unsigned long long nCapture;',
        '    unsigned long long n10, n18, n20;',
        '    explicit Function_%s(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }' % V,
        '    Function_%s(const void* pVtbl, unsigned long long nCaptured)' % V,
        '    {', '        nCapture = nCaptured;', '        nWord = (unsigned long long)pVtbl;', '    }',
        '    Function_%s(Function_%s&& tOther)' % (V, V),
        '    {', '        nWord = tOther.nWord;', '        nCapture = tOther.nCapture;', '        tOther.nWord = 0;',
        '    }',
        '    Function_%s& operator=(Function_%s&& tOther);   // 0x00000001407D6AF0' % (V, V),
        '    ~Function_%s()' % V, '    {',
        '        Callable_%s* pTarget = (nWord & 1) ? (Callable_%s*)(nWord & ~1ull) : (Callable_%s*)this;' % (V, V, V),
        '        if (pTarget)', '        {', '            pTarget->Destroy(false);',
        '            sub_000000014005F1C0((Tagged14005F1C0*)this);', '        }', '    }', '};', '',
        ] + (apply_struct(V) if p.get('apply') else []) + [
        'struct OptionalInt_%s' % V, '{', '    int nValue;', '    bool bHasValue;',
        '    OptionalInt_%s& operator=(int n)' % V, '    {', '        if (bHasValue)', '            nValue = n;',
        '        else', '        {', '            nValue = n;', '            bHasValue = true;', '        }',
        '        return *this;', '    }', '};', '',
        'struct Range_%s' % V, '{', '    int nMin;', '    int nMax;', '};', '',
        'struct Setting_%s' % V, '{',
        '    Setting_%s(const char* szName, Function_%s tOnChange);   // 0x00000001400A3CB0' % (V, V),
        '    ~Setting_%s();   // 0x00000001400A3DB0' % V,
        '    char pad00[0x30];', '    int nFlags;                       // +0x30',
        '    OptionalInt_%s tMin;              // +0x34' % V, '    OptionalInt_%s tMax;              // +0x3C' % V,
        '    char pad44[0xC8 - 0x44];', '    Function_%s tValidator;           // +0xC8' % V] +
        (['    Function_%s tOnSet;               // +0xF0' % V, '    Function_%s tOnReset;             // +0x118' % V,
          '    void SetHandlers(Function_%s tSet, Function_%s tReset)' % (V, V), '    {',
          '        tOnSet = (Function_%s&&)tSet;' % V, '        tOnReset = (Function_%s&&)tReset;' % V, '    }']
         if p['form'] == 'handlers' else []) +
        (['    char padF0[0x%X - 0xF0];' % p['apply']['member'],
          '    Function2_%s tOnApply;            // +0x%X' % (V, p['apply']['member'])] if p.get('apply') else []) +
        ['};', '',
        '// 0x%s' % O, 'extern const char g_%s[];' % O] +
        (['// 0x%s' % full(p['validator']), 'extern const char g_%s[];' % full(p['validator'])]
         if p['form'] in ('full', 'handlers') else []) +
        (['// 0x%s' % full(p[k]) if j == 0 else 'extern const char g_%s[];' % full(p[k])
          for k in ('set', 'reset') for j in (0, 1)] if p['form'] == 'handlers' else []) +
        ([code_decl(p['apply']['code']), '// 0x%s' % full(p['apply']['vtbl']),
          'extern const char g_%s[];' % full(p['apply']['vtbl'])] if p.get('apply') else []) + ['',
        '// 0x%s' % V, 'Setting_%s* sub_%s()' % (V, V), '{',
        '    static Setting_%s s_tSetting(%s, Function_%s(g_%s));' % (V, literal(p['name']), V, O)] +
        (['    s_tSetting.nFlags = %d;' % p['flag']]
         if p['form'] in ('full', 'flag') or (p['form'] == 'handlers' and not p['late']) else []) +
        (['    s_tSetting.tMin = %d;' % p['lo'], '    s_tSetting.tMax = %d;' % p['hi'],
          '    Range_%s tRange = { %d, %d };' % (V, p['lo'], p['hi']),
          '    s_tSetting.tValidator = Function_%s(g_%s, *(unsigned long long*)&tRange);' % (V, full(p['validator']))]
         if p['form'] in ('full', 'handlers') else []) +
        (['    s_tSetting.nFlags = %d;' % p['flag']] if p['form'] == 'handlers' and p['late'] else []) +
        (['    s_tSetting.SetHandlers(Function_%s(g_%s), Function_%s(g_%s));' % (V, full(p['set']), V, full(p['reset']))]
         if p['form'] == 'handlers' else []) +
        (['    s_tSetting.tOnApply = Function2_%s(g_%s, (unsigned long long)&sub_%s);'
          % (V, full(p['apply']['vtbl']), full(p['apply']['code']))] if p.get('apply') else []) +
        ['    return &s_tSetting;', '}'])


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
            sys.exit('0x%X is not a setting singleton of this shape' % v)
        print(gen(v, p))
    else:
        sys.exit(__doc__)
