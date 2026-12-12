"""Virtual copy/move of a stored callable (std::function-style): base vtable 0x141717548, the captured members, then
the derived vtable. Handles plain member copies, block copies (movups runs), weak-reference copies (lock xadd [rep+0Ch]),
lock-if-alive copies (cmpxchg loop on [rep+8]) and moves that zero the source with xor. Moves that zero with an
immediate (`mov qword [rcx+o],0`) are left out: the original keeps the next load after the store, ours hoists it.

  python contrib/families/callable_copy.py scan     open VAs this generator handles, one per line
  python contrib/families/callable_copy.py gen VA   the candidate source on stdout (exit 1 if the shape is unknown)
"""
import sys, re
import capstone
from familylib import image, functions, taken, short


class Unknown(Exception):
    pass


def generate(img, va, ln):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); md.detail = True
    ins = list(md.disasm(img.read(va - 0x140000000, ln), va))
    def fail(why): raise Unknown('%X: %s' % (va, why))
    def ripref(i): return i.address + i.size + i.operands[1].mem.disp
    if not (ins[0].mnemonic == 'lea' and ripref(ins[0]) == 0x141717548 and ins[1].op_str == 'qword ptr [rdx], rax'): fail('head')
    if not (ins[-1].mnemonic == 'ret' and ins[-2].op_str == 'rax, rdx' and ins[-3].op_str == 'qword ptr [rdx], rax' and ins[-4].mnemonic == 'lea'): fail('tail')
    derived = ripref(ins[-4])
    body = ins[2:-4]
    W = {'xmmword': 16, 'qword': 8, 'dword': 4, 'word': 2, 'byte': 1}
    T = {16: 'Pair_%s' % ('%016X' % va), 8: 'void*', 4: 'int', 2: 'short', 1: 'char'}
    fields = {}   # off -> (size, kind)
    stmts = []
    memre = re.compile(r'(xmmword|qword|dword|word|byte) ptr \[(rcx|rdx|r8)(?: \+ (0x[0-9a-f]+|\d+))?\]$')
    def mem(s):
        m = memre.match(s)
        if not m: return None
        return W[m.group(1)], m.group(2), int(m.group(3), 0) if m.group(3) else 0
    k = 0; zero_reg = False
    while k < len(body):
        i = body[k]; a, _, b = i.op_str.partition(', ')
        if i.mnemonic in ('mov', 'movzx', 'movups') and mem(b) and mem(b)[1] == 'rcx' and k + 1 < len(body):
            sz, _, off = mem(b); j = body[k + 1]; a2, _, b2 = j.op_str.partition(', ')
            d = mem(a2)
            if j.mnemonic not in ('mov', 'movups') or not d or d[1] != 'rdx' or d[2] != off or d[0] != sz: fail('copy at %X' % i.address)
            if a == 'r8' and k + 5 < len(body) and body[k+2].op_str == 'r8, r8' and body[k+3].mnemonic == 'je' \
               and body[k+4].op_str == 'eax, 1' and body[k+5].mnemonic.endswith('xadd') and body[k+5].op_str.startswith('dword ptr [r8 + 0xc]'):
                fields[off] = (8, 'rep'); stmts.append(('weak', off)); k += 6; continue
            if a == 'r8' and k + 9 < len(body) and body[k+2].op_str == 'r8, r8' and body[k+3].mnemonic == 'je' \
               and body[k+4].op_str == 'eax, dword ptr [r8 + 8]' and body[k+5].op_str == 'eax, eax' and body[k+6].mnemonic == 'je':
                # find the fail store: mov qword ptr [rdx + P], 0 just before the derived lea
                m = k + 7
                while m < len(body) and not body[m].op_str.endswith(', 0'): m += 1
                if m >= len(body): fail('lock tail')
                pz = mem(body[m].op_str.partition(', ')[0])
                if not pz or pz[1] != 'rdx': fail('lock fail store')
                fields[off] = (8, 'rep'); stmts.append(('lock', (off, pz[2]))); k = m + 1; continue
            if sz == 16:
                end = off + 16; k += 2
                while k + 1 < len(body):
                    x, y = body[k], body[k+1]
                    xs = mem(x.op_str.partition(', ')[2]); ys = mem(y.op_str.partition(', ')[0])
                    if not (x.mnemonic in ('mov', 'movups') and y.mnemonic in ('mov', 'movups') and xs and ys and xs[1] == 'rcx' and ys[1] == 'rdx' and xs[2] == end == ys[2] and xs[0] == ys[0] and xs[0] in (8, 16)): break
                    end += xs[0]; k += 2
                fields[off] = (end - off, 'blob'); stmts.append(('copy', off)); continue
            fields.setdefault(off, (sz, 'plain'))
            if fields[off][0] != sz: fail('size clash')
            stmts.append(('copy', off)); k += 2; continue
        if i.mnemonic == 'mov' and b == '0' and mem(a) and mem(a)[1] == 'rcx':
            fail('immediate-zero move (open: the original keeps the next load after the store)')
            sz, _, off = mem(a); fields.setdefault(off, (sz, 'plain'))
            stmts.append(('zero', off)); k += 1; continue
        if i.mnemonic.startswith('nop'): k += 1; continue
        if i.mnemonic == 'xor' and i.op_str == 'eax, eax': zero_reg = True; k += 1; continue
        if i.mnemonic == 'mov' and zero_reg and mem(a) and mem(a)[1] == 'rcx' and b in ('rax', 'eax', 'ax', 'al'):
            sz, _, off = mem(a); fields.setdefault(off, (sz, 'plain'))
            stmts.append(('zero', off)); k += 1; continue
        fail('unknown %X %s %s' % (i.address, i.mnemonic, i.op_str))
    full = '%016X' % va; D = '%016X' % derived
    moves = any(s[0] == 'zero' for s in stmts)
    out = []
    if any(s[0] == 'weak' for s in stmts):
        out += ['extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);', '#pragma intrinsic(_InterlockedExchangeAdd)', '',
                'struct RefCount_%s' % full, '{', '    void** pVtbl;', '    long nUses;', '    long nWeaks;', '};', '']
    for o in sorted(fields):
        if fields[o][1] == 'blob':
            out += ['struct Block_%s_%X' % (full, o), '{', '    void* aValues[%d];' % (fields[o][0] // 8), '};', '']
    if any(s[0] == 'lock' for s in stmts):
        out += ['extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);', '#pragma intrinsic(_InterlockedCompareExchange)', '',
                'struct RefCount_%s' % full, '{', '    void** pVtbl;', '    volatile long nUses;', '    long nWeaks;', '};', '',
                'inline bool IncrementIfNonZero_%s(RefCount_%s* pRep)' % (full, full), '{', '    long nCount = pRep->nUses;', '    while (nCount != 0)', '    {',
                '        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);', '        if (nOld == nCount)', '            return true;',
                '        nCount = nOld;', '    }', '    return false;', '}', '']
    out += ['extern void* g_0000000141717548[];   // 0x0000000141717548', 'extern void* g_%s[];   // 0x%s' % (D, D), '',
            'struct Callable_%s' % full, '{', '    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place']
    pos = 8
    for off in sorted(fields):
        sz, kind = fields[off]
        if off < pos: fail('overlap')
        if off > pos: out.append('    char aPad_%X[%d];' % (pos, off - pos))
        t = 'RefCount_%s*' % full if kind == 'rep' else T.get(sz)
        if kind == 'blob': out.append('    Block_%s_%X tBlock_%X;' % (full, off, off)); pos = off + sz; continue
        out.append('    %s %s_%X;' % (t, 'pRep' if kind == 'rep' else {8: 'p', 4: 'n', 2: 'w', 1: 'b'}[sz] + 'Field', off))
        pos = off + sz
    out += ['};', '']
    name = lambda off: ('tBlock_%X' % off) if fields[off][1] == 'blob' else ('pRep_%X' if fields[off][1] == 'rep' else {8: 'pField_%X', 4: 'nField_%X', 2: 'wField_%X', 1: 'bField_%X'}[fields[off][0]]) % off
    what = 'move' if moves else 'copy'
    out += ['// 0x%s' % full,
            'Callable_%s* sub_%s(%sCallable_%s* pThis, Callable_%s* pWhere)' % (full, full, '' if moves else 'const ', full, full), '{',
            '    pWhere->pVtbl = g_0000000141717548;']
    for kind, off in stmts:
        n = name(off) if not isinstance(off, tuple) else None
        if kind == 'copy': out.append('    pWhere->%s = pThis->%s;' % (n, n))
        elif kind == 'zero': out.append('    pThis->%s = 0;' % n)
        elif kind == 'lock':
            o, z = off
            out += ['    RefCount_%s* pRep = pThis->%s;' % (full, name(o)), '    pWhere->%s = pRep;' % name(o), '    if (pRep && !IncrementIfNonZero_%s(pRep))' % full, '        pWhere->%s = 0;' % name(z)]
        else:
            out += ['    RefCount_%s* pRep = pThis->%s;' % (full, n), '    pWhere->%s = pRep;' % n, '    if (pRep)', '        _InterlockedExchangeAdd(&pRep->nWeaks, 1);']
    out += ['    pWhere->pVtbl = g_%s;' % D, '    return pWhere;', '}']
    return '// The virtual %s of a callable: base vtable, captured state, derived vtable.\n' % what + '\n'.join(out)


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if ln > 200 or short(v) in busy:
                continue
            head = img.read(v - 0x140000000, 10)
            if head[:3] != b'\x48\x8d\x05' or head[7:10] != b'\x48\x89\x02':
                continue
            try:
                generate(img, v, ln)
                print('0x%X' % v)
            except (Unknown, IndexError, KeyError):
                pass
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        try:
            print(generate(img, v, ln))
        except (Unknown, IndexError, KeyError) as e:
            sys.exit('not handled: %s' % e)
    else:
        sys.exit(__doc__)
