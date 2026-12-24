#!/usr/bin/env python3
"""EnTT's reflection thunks, written as instances of the published templates (Source/Include/entt, EnTT 3.6.0).

  enttmeta.py <VA> [--try]    writes work/<VA>/enttmeta_draft.cpp

meta_factory::func and ::data make one function per reflected function or data member:

  internal::invoke<Type, Candidate, Policy>   casts each argument (meta_any::allow_cast, then try_cast), calls Candidate,
                                              and returns its result in a meta_any
  internal::getter<Type, Data, Policy>        try_casts the instance and returns a data member, or an accessor's result

The disassembly names every cast, the candidate, the result's type node and its any operations. What it does not name is
what kind of type each argument is (a pointer, an enum, a small class): the kinds that fit the loads are tried in turn,
and the judge decides.
"""
import itertools, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import pbgen

SWAP, VOID_NODE, EMPTY, EMPTY_META = 0x140170700, 0x14050B660, 0x140078600, 0x140063C80
WIDTH = {'byte': 1, 'word': 2, 'dword': 4, 'qword': 8, 'xmmword': 16}
A = lambda x: '%016X' % x


class Shape(ValueError):
    pass


def walk(va):
    """The instructions, with rip-relative leas resolved: [(address, mnemonic, operands, target or None)]."""
    out = []
    L = pbgen.disasm(va)
    for k, (a, m, o) in enumerate(L):
        t = None
        if m == 'call' and o.startswith('0x'):
            t = int(o, 16)
        r = re.search(r'\[rip ([+-]) (0x[0-9a-f]+|\d+)\]', o)
        if r and k + 1 < len(L):
            t = L[k + 1][0] + (1 if r.group(1) == '+' else -1) * int(r.group(2), 0)
        out.append((a, m, o, t))
    return out


def size_of(va):
    return (functions().get(va_key(va)) or {}).get('size')


def result(block):
    """(any operations, type node) of the meta_any a block of code builds, None where it is a void one."""
    ops = [t for a, m, o, t in block if m == 'lea' and t and t not in (EMPTY, EMPTY_META) and va_key(t) in functions()]
    node = [t for a, m, o, t in block if m == 'call' and t]
    return ops, node


def cast_lines(typ, const, try_, node_seq):
    """try_cast<Type>'s declaration, or what it uses where it is inlined."""
    if node_seq:
        return ('template<> entt::internal::meta_type_node* entt::internal::meta_node<%s>::resolve() noexcept;   // 0x%s\n'
                'template<> entt::id_type entt::type_seq<%s>::value() noexcept;   // 0x%s' % (typ, A(node_seq[0]), typ, A(node_seq[1])))
    return 'template<> %s%s* entt::meta_any::try_cast<%s%s>();   // 0x%s' % (const, typ, const, typ, A(try_))


HEAD = '''// EnTT 3.6 (MIT) %s
// iblis: std:c++17
#include "entt/entt.hpp"

'''


def names_for_result(val, ops, node, ref):
    out = []
    if ops:
        out.append('template<> const void* entt::any::basic_vtable<%s>(const operation, const any&, const void*);   // 0x%s'
                   % (val + ref, A(ops)))
    out.append('template<> entt::internal::meta_type_node* entt::internal::meta_node<%s>::resolve() noexcept;   // 0x%s' % (val, A(node)))
    return out


# a value's kinds by size: (declaration, spelling)
def value_kinds(size, name):
    plain = {1: ['unsigned char', 'bool'], 2: ['unsigned short'], 4: ['int', 'float'], 8: ['unsigned long long', 'double']}
    out = []
    if size in (1, 2, 4, 8):
        out.append(('enum class %s : %s;' % (name, {1: 'unsigned char', 2: 'unsigned short', 4: 'int', 8: 'unsigned long long'}[size]), name))
        for t in plain[size]:
            out.append(('struct %s\n{\n    %s value;\n};' % (name, t), name))
        if size == 4:
            out.append(('struct %s\n{\n    unsigned char aBytes[4];\n};' % name, name))
        if size == 8:
            out.append(('struct %s\n{\n    float fX;\n    float fY;\n};' % name, name))
            out.append(('struct %s\n{\n    int nX;\n    int nY;\n};' % name, name))
            out.append(('struct %sObject;\nusing %s = %sObject*;' % (name, name, name), name + 'Object*'))
        for t in plain[size] + ({4: ['unsigned int'], 8: ['__int64']}.get(size, [])):
            out.append(('using %s = %s;' % (name, t), {'unsigned long long': 'unsigned __int64'}.get(t, t)))
    elif size == 12:
        out.append(('struct %s\n{\n    float aValue[3];\n};' % name, name))
        out.append(('struct %s\n{\n    unsigned long long nFirst;\n    int nSecond;\n};' % name, name))
    elif size == 16:
        out.append(('struct %s\n{\n    unsigned long long nFirst;\n    unsigned long long nSecond;\n};' % name, name))
        out.append(('struct %s\n{\n    float aValue[4];\n};' % name, name))
        out.append(('struct alignas(16) %s\n{\n    float aValue[4];\n};' % name, name))
    return out


def inlined_try(L):
    """Where try_cast<Type> is inlined: (the code from its result on, the type's node, its sequence number's function)."""
    calls = [k for k, x in enumerate(L) if x[1] == 'call']
    t = [L[k][3] for k in calls]
    # node, vtable TYPE, value(), value(), vtable CADDR, find_if, vtable CADDR, cast
    if len(t) < 9 or None in (t[0], t[2], t[3], t[5]) or t[2] != t[3] or t[1] or t[4] or t[6] or t[7] or size_of(t[5]) != 129:
        raise Shape('neither a getter nor an invoke')
    return [(L[calls[7]][0], 'call', '', 0)] + L[calls[7] + 1:], t[0], t[2]


def getter(va, L, node_seq=None):
    v = '%X' % va
    calls = [k for k, x in enumerate(L) if x[1] == 'call']
    try_ = L[calls[0]][3]
    swap = [k for k in calls if L[k][3] == SWAP][0]
    mid = [k for k in calls[1:] if k < swap]
    if try_ is None or not mid:
        raise Shape('a getter with no value')
    if any(L[k][3] is None for k in mid):
        return heap_getter(va, L, try_, mid, node_seq)
    node = L[mid[-1]][3]
    ops = [x[3] for x in L[calls[0]:mid[-1]] if x[1] == 'lea' and x[3] and x[3] not in (EMPTY, EMPTY_META) and va_key(x[3]) in functions()]
    if len(ops) != 1:
        raise Shape('%d candidates for the value\'s operations' % len(ops))
    val, typ = 'Value_' + v, 'Type_' + v
    drafts = []

    def unit(what, types, value, ref, tc, data, policy):
        inst = '%s%s' % (tc, typ)
        body = names_for_result(value, ops[0], node, ref) + [
            cast_lines(typ, tc, try_, node_seq), '', '// 0x%s' % A(va),
            'template entt::meta_any entt::internal::getter<%s, %s, entt::%s>(entt::meta_handle);' % (typ, data, policy), '']
        return HEAD % ('internal::getter for %s: its value in a meta_any.' % what) + types + '\n\n' + '\n'.join(body)
    if len(mid) == 2:
        f = L[mid[0]][3]
        note = '\n// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code'
        # a const member function: the instance is then cast to const Type
        for c, ref, pol in (('', '&', 'as_ref_t'), ('const ', ' const&', 'as_cref_t'), ('const ', ' const&', 'as_ref_t')):
            for tc, q in (('const ', ' const'), ('', '')):
                drafts.append(unit('an accessor', 'struct %s;\nstruct %s\n{\n    %s%s& sub_%s()%s;   // 0x%s%s\n};' % (
                    val, typ, c, val, A(f), q, A(f), note), val, ref, tc, '&%s::sub_%s' % (typ, A(f)), pol))
        for c, ref, pol in (('', '&', 'as_ref_t'), ('const ', ' const&', 'as_cref_t')):
            for tc in (('', 'const ') if not c else ('const ', '')):
                drafts.append(unit('an accessor', 'struct %s;\nstruct %s;\n%s%s& sub_%s(%s%s& tInstance);   // 0x%s' % (
                    val, typ, c, val, A(f), tc, typ, A(f)) + note, val, ref, tc, '&sub_' + A(f), pol))
        for size in (8, 4, 1):
            for decl, sp in value_kinds(size, val):
                for tc, q in (('const ', ' const'), ('', '')):
                    drafts.append(unit('an accessor', '%s\nstruct %s\n{\n    %s sub_%s()%s;   // 0x%s%s\n};' % (
                        decl, typ, val, A(f), q, A(f), note), sp, '', tc, '&%s::sub_%s' % (typ, A(f)), 'as_is_t'))
                for tc in ('const ', ''):
                    drafts.append(unit('an accessor', '%s\nstruct %s;\n%s sub_%s(%s%s& tInstance);   // 0x%s' % (
                        decl, typ, val, A(f), tc, typ, A(f)) + note, sp, '', tc, '&sub_' + A(f), 'as_is_t'))
        return drafts
    if len(mid) != 1:
        raise Shape('%d calls before the type node' % (len(mid) - 1))
    reads = []
    for a, m, o, t in L[calls[0] + 1:mid[-1]]:
        r = re.search(r'(byte|word|dword|qword|xmmword) ptr \[(?:rax|rcx|rdx)(?: \+ (0x[0-9a-f]+|\d+))?\]$', o)
        if r and not m.startswith('lea'):
            reads.append((int(r.group(2) or '0', 0), WIDTH[r.group(1)]))
    if reads:
        off, size = min(reads)[0], max(o + w for o, w in reads) - min(reads)[0]
        for decl, sp in value_kinds(size, val):
            pad = '    char aUnknown00[0x%X];\n' % off if off else ''
            drafts.append(unit('a data member', '%s\nstruct %s\n{\n%s    %s tValue;                   // 0x%02X\n};' % (decl, typ, pad, val, off),
                               sp, '', 'const ', '&%s::tValue' % typ, 'as_is_t'))
        return drafts
    # the member by reference
    off = 0
    for a, m, o, t in L[calls[0] + 1:mid[-1]]:
        r = re.match(r'(?:add rax, |lea \w+, \[rax \+ )(0x[0-9a-f]+|\d+)', m + ' ' + o)
        if r:
            off = int(r.group(1), 0)
    pad = '    char aUnknown00[0x%X];\n' % off if off else ''
    for tc, ref, pol in (('', '&', 'as_ref_t'), ('const ', ' const&', 'as_cref_t')):
        drafts.append(unit('a data member', 'struct %s\n{\n    char aUnknown[0x20];\n};\nstruct %s\n{\n%s    %s tValue;                   // 0x%02X\n};'
                           % (val, typ, pad, val, off), val, ref, tc, '&%s::tValue' % typ, pol))
    return drafts


def heap_getter(va, L, try_, mid, node_seq=None):
    """A getter whose value does not fit the any: `new Value{...}` through the game's allocator."""
    v = '%X' % va
    val, typ = 'Value_' + v, 'Type_' + v
    ind = [k for k in mid if L[k][3] is None]
    if len(ind) != 1 or L[mid[-1]][3] is None:
        raise Shape('%d indirect calls before the type node' % len(ind))
    node, k0 = L[mid[-1]][3], ind[0]
    ops = [x[3] for x in L[:mid[-1]] if x[1] == 'lea' and x[3] and x[3] not in (EMPTY, EMPTY_META) and va_key(x[3]) in functions()]
    if len(ops) != 1:
        raise Shape('%d candidates for the value\'s operations' % len(ops))
    size = align = None
    for a, m, o, t in L[max(0, k0 - 8):k0]:
        r = re.match(r'(edx|r8d), (0x[0-9a-f]+|\d+)$', o)
        if m == 'mov' and r:
            if r.group(1) == 'edx':
                size = int(r.group(2), 0)
            else:
                align = int(r.group(2), 0)
        r = re.match(r'r8d, \[rdx ([+-]) (0x[0-9a-f]+|\d+)\]$', o)
        if m == 'lea' and r:
            align = size + (1 if r.group(1) == '+' else -1) * int(r.group(2), 0)
        r = re.match(r'edx, \[r8 ([+-]) (0x[0-9a-f]+|\d+)\]$', o)
        if m == 'lea' and r and align:
            size = align + (1 if r.group(1) == '+' else -1) * int(r.group(2), 0)
    if not size or not align:
        raise Shape('the size of the value is not plain')
    copy = [L[k][3] for k in mid if k > k0][:-1]
    between = L[k0 + 1:mid[-1]]
    off = 0
    for a, m, o, t in between:
        r = re.match(r'rdx, \[r\w+ \+ (0x[0-9a-f]+|\d+)\]$', o)
        if m == 'lea' and r and 'rsp' not in o:
            off = int(r.group(1), 0)
    for a, m, o, t in L[[k for k, x in enumerate(L) if x[1] == 'call'][0] + 1:k0]:
        r = re.match(r'(?:\w+, \[rax \+ |rax, )(0x[0-9a-f]+|\d+)\]?$', o)
        if (m == 'lea' or m == 'add') and r:
            off = int(r.group(1), 0)
    pad = '    char aUnknown00[0x%X];\n' % off if off else ''
    new = ('    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, %d); }\n'
           '    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }\n' % align)
    if len(copy) == 1:
        bodies = ['    %s(const %s& other);   // 0x%s\n' % (val, val, A(copy[0])) + new + '\n    char aData[0x%X];' % size]
    elif not copy:
        bodies = [new + '\n    %s aData[%d];' % (t, size // n) for t, n in (
            ('unsigned long long', 8), ('int', 4), ('float', 4), ('unsigned char', 1)) if size % n == 0]
    else:
        raise Shape('%d calls copy the value' % len(copy))
    out = []
    for b in bodies:
        for tc in ('const ', ''):
            for how in (['accessor'] if False else ['member']):
                out.append((HEAD % 'internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.').replace(
                    '#include "entt/entt.hpp"\n', '#include "D2R/Allocator.h"\n#include "entt/entt.hpp"\n') +
                    'struct %s\n{\n%s\n};\nstruct %s\n{\n%s    %s tValue;                   // 0x%02X\n};\n\n' % (val, b, typ, pad, val, off)
                    + '\n'.join(names_for_result(val, ops[0], node, '') + [
                        cast_lines(typ, tc, try_, node_seq), '', '// 0x%s' % A(va),
                        'template entt::meta_any entt::internal::getter<%s, &%s::tValue, entt::as_is_t>(entt::meta_handle);' % (typ, typ), '']))
    return out


# an argument's kinds by the width of its load: (declaration, spelling, spelling its try_cast takes)
def arg_kinds(width, name, floating):
    ptr = ('struct %s;' % name, name + '*', name + '* const')
    pod = lambda body: ('struct %s\n{\n%s\n};' % (name, body), name, 'const ' + name)
    cls = lambda t: ('struct %s\n{\n    %s value;\n    %s(const %s& other) : value(other.value) {}\n};' % (name, t, name, name), name, 'const ' + name)
    enum = lambda t: ('enum class %s : %s;' % (name, t), name, 'const ' + name)
    if width is None:
        return [('struct %s;' % name, 'const %s&' % name, 'const ' + name), ('struct %s;' % name, name + '&', name)]
    if width == 8:
        return [ptr, pod('    void* pValue;'), cls('unsigned long long'), enum('unsigned long long'), pod('    float fX;\n    float fY;')] if not floating \
            else [('', 'double', 'const double'), pod('    float fX;\n    float fY;')]
    if width == 4:
        return [enum('int'), pod('    int nValue;'), cls('int')] if not floating else [('', 'float', 'const float'), pod('    float fValue;')]
    if width == 1:
        return [('', 'bool', 'const bool'), enum('unsigned char'), pod('    unsigned char nValue;')]
    if width == 2:
        return [enum('unsigned short')]
    if width == 12:
        return [pod('    float aValue[3];'), pod('    unsigned long long nFirst;\n    int nSecond;')]
    return [pod('    unsigned long long nFirst;\n    unsigned long long nSecond;'), pod('    float aValue[4];')]


# the kind (its place in arg_kinds) that matched an argument type elsewhere, by the address of its allow_cast
KNOWN = {0x1405354C0: 0, 0x1405355C0: 0, 0x1405356C0: 1, 0x1405357C0: 2}


def invoke(va, L):
    v = '%X' % va
    calls = [k for k, x in enumerate(L) if x[1] == 'call']
    if L[calls[0]][3] != SWAP:
        raise Shape('not an invoke')
    direct = [(k, L[k][3]) for k in calls[1:]]
    allow = []
    while direct and direct[0][1] and size_of(direct[0][1]) == 249:
        allow.append(direct.pop(0))
    n = len(allow)
    trys = direct[:n]
    if not n or len(trys) != n or any(size_of(t) != 219 for _, t in trys):
        raise Shape('%d allow_casts, then %s' % (n, [size_of(t) if t else None for _, t in direct[:n + 1]]))
    rest = direct[n:]
    if len(rest) < 2 or not rest[0][1]:
        raise Shape('the candidate is called indirectly or inlined')
    cand = rest[0][1]
    node = rest[1][1]
    ops = [x[3] for x in L[rest[0][0]:rest[1][0]] if x[1] == 'lea' and x[3] and x[3] not in (EMPTY, EMPTY_META) and va_key(x[3]) in functions()]
    # what each cast's result is loaded as
    widths = []
    for j, (k, t) in enumerate(trys):
        w, fl, seen, reg = [], False, set(), {'rax'}
        for a, m, o, _ in L[k + 1:(trys[j + 1][0] if j + 1 < n else rest[0][0])]:
            r = re.search(r', (byte|word|dword|qword|xmmword) ptr \[(\w+)(?: \+ (0x[0-9a-f]+|\d+))?\]$', o)
            if r and r.group(2) in reg and r.group(2) != 'rsp':
                w.append(WIDTH[r.group(1)])
                fl = fl or (m.startswith('movs') and 'xmm' in o)
            c = re.match(r'(\w+), rax$', o)
            if m == 'mov' and c:
                reg.add(c.group(1))
        widths.append((sum(w) or None, fl))
    order = list(range(n - 1, -1, -1))               # arguments are cast from the last to the first
    names, uniq = [], {}
    for i, (k, t) in enumerate(allow):
        uniq.setdefault(t, len(uniq) + 1)
        names.append('Arg%d_%s' % (uniq[t], v))
    kinds = {}
    for j, i in enumerate(order):
        k = arg_kinds(widths[j][0], names[i], widths[j][1])
        known = KNOWN.get(allow[i][1])
        kinds.setdefault(names[i], k if known is None or known >= len(k) else [k[known]] + k[:known] + k[known + 1:])
    ret = [('', 'void', 'as_is_t', '')] if node == VOID_NODE else []
    if node != VOID_NODE:
        if len(ops) != 1:
            raise Shape('a result with %d candidate operations' % len(ops))
        val = 'Result_' + v
        read = [WIDTH[r.group(1)] for a, m, o, t in L[rest[0][0] + 1:rest[1][0]]
                for r in [re.search(r', (byte|word|dword|qword|xmmword) ptr \[rax(?: \+ (?:0x[0-9a-f]+|\d+))?\]$', o)] if r and m != 'lea']
        if read:           # returned by reference, and copied into the any
            ret += [(d, sp, 'as_is_t', '&') for d, sp in value_kinds(sum(read), val)]
        else:
            wide = [WIDTH[r.group(1)] for a, m, o, t in L[rest[0][0] + 1:rest[1][0]]
                    for r in [re.match(r'(byte|word|dword|qword) ptr \[\w+ \+ (?:8|0x[0-9a-f]+)\], (?:rax|eax|ax|al|xmm0)$', o)] if r]
            for size in dict.fromkeys(wide + [8, 4, 1]):
                ret += [(d, sp, 'as_is_t', '') for d, sp in value_kinds(size, val)]
        ret += [('struct %s;' % val, val, 'as_ref_t', '&'), ('struct %s;' % val, val, 'as_cref_t', ' const&')]
    drafts = []
    uns = list(dict.fromkeys(names))
    grid = list(itertools.product(range(len(ret)), *[range(len(kinds[x])) for x in uns]))
    grid.sort(key=lambda g: (sum(1 for x in g if x), sum(g)))          # the likeliest first, then one change at a time
    for g in grid:
        d, r, pol, ref = ret[g[0]]
        combo = [kinds[x][i] for x, i in zip(uns, g[1:])]
        if True:
            pick = dict(zip(uns, combo))
            out = [x[0] for x in combo if x[0]] + ([d] if d else []) + ['']
            if node != VOID_NODE:
                out += names_for_result(r, ops[0], node, '' if pol == 'as_is_t' else ref)
            done = set()
            for i, (k, t) in enumerate(allow):
                if t in done:
                    continue
                done.add(t)
                sp, ty = pick[names[i]][1:]
                tv = trys[order.index(i)][1]
                out.append('template<> bool entt::meta_any::allow_cast<%s>();   // 0x%s' % (sp, A(t)))
                out.append('template<> %s* entt::meta_any::try_cast<%s>();   // 0x%s' % (ty, ty, A(tv)))
            rt = r + ref if ref != ' const&' else 'const %s&' % r
            out += ['%s sub_%s(%s);   // 0x%s' % (rt, A(cand), ', '.join(pick[x][1] for x in names), A(cand)), '', 'struct Type_%s;' % v, '',
                    '// 0x%s' % A(va), 'entt::meta_any sub_%s(entt::meta_handle instance, entt::meta_any* args)' % A(va), '{',
                    '    return entt::internal::invoke<Type_%s, &sub_%s, entt::%s>(std::move(instance), args, std::make_index_sequence<%d>{});'
                    % (v, A(cand), pol, n), '}', '']
            drafts.append(HEAD % 'internal::invoke for a function reflected with meta_factory::func: casts the arguments and calls it.' + '\n'.join(out))
    return drafts


def drafts(va):
    L = walk(va)
    calls = [x[3] for x in L if x[1] == 'call']
    if not calls or SWAP not in calls:
        raise Shape('no any is swapped')
    if calls[0] == SWAP:
        return invoke(va, L)
    if size_of(calls[0]) == 219:
        return getter(va, L)
    rest, node, seq = inlined_try(L)
    return getter(va, rest, (node, seq))


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    va = int(sys.argv[1], 16)
    d = drafts(va)
    w = os.path.join(WORK, '%X' % va)
    os.makedirs(w, exist_ok=True)
    print(len(d), 'drafts')
    if '--try' in sys.argv:
        import family
        img = Image(settings()['image'])
        import match
        for k, t in enumerate(d):
            open(os.path.join(w, 'candidate.cpp'), 'w').write(t)
            r = match.run(va_key(va), os.path.join(w, 'candidate.cpp'), img, log=False)
            print(k, r['status'], (r['problems'] or [''])[0][:200])
            if r['status'] in ('EQUAL', 'INCONSISTENT'):
                d = [t]
                break
    open(os.path.join(w, 'enttmeta_draft.cpp'), 'w').write(d[0])


if __name__ == '__main__':
    main()
