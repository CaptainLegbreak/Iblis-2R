#!/usr/bin/env python3
"""Compare a function that passes a constant 0 for a register argument its callee never reads.

LTCG removes the setup of such an argument (build/ltcg_dropped_args.json, tools/ltcg.py): in the original it never existed. Our
compiler sets a register to 0 with `xor r9d, r9d`, which changes the flags, so it goes ahead of other instructions, a zero can be
shared with other uses, and other constants can be built from it. Taking the xor out afterwards leaves the rest where the zero
had put it. A source with any other constant there gets `mov r9d, 0x100`, which stands alone and leaves no trace, but that constant
is made up. This pass keeps the 0 in the source and compiles a second copy of the unit in which exactly those zeros are the
number; tools/ltcg.py then removes its setup as it removes any other, and the result is compared byte for byte.

Two numbers are tried in turn, because the compiler has two ways to set a register to a constant:
- STANDIN, `mov r9d, 0x2B7E1516`: it depends on nothing;
- a small one (SMALL), which the compiler builds from a register that holds 0 at the call, `lea r9d, [rbx + 0x6B]`, when there is one.
  It comes after the instruction that made that 0, so the moves around it can stand in another order (0x14046E1E0, 0x14044EB20).

It accepts nothing that a made-up constant in the source wouldn't get accepted already: the argument's value is free, because
the reviewed entry says that no path of the callee reads it. What is new is that the source can say 0. The pass refuses unless all of this
holds:
- the argument is one of the first four and in the reviewed table, never one only ltcg_prove.py proved;
- in the preprocessed unit (so macros don't matter) the callee is only declared and called by its name; a zero is replaced
  only where it is the whole argument (0, 0u, 0ll, nullptr, in brackets or not) of a call. A callee may have its
  body in the unit: the table is looked up by the callee's marker, and match.py compares every marked body at its own address, so one
  that reads the parameter isn't equal;
- the compiler itself confirms, in the copy, that the name is one function, not an overload set, and that the parameter is a plain
  number, enum or pointer (`Param` below), so no constructor or conversion of ours sees the number, and that no struct is returned, whose
  hidden pointer would count as an argument;
- a control copy that differs from the other in one thing only, 0 where that one has the number, gives the function's code and
  relocations exactly as the unit itself does. So the copy is the source, but for the number.
STANDIN occurs nowhere in the original's code (tools/standin_test.py checks it), and the small number is one whose byte occurs nowhere in
the original function, so a use of either that isn't removed can't be equal.

attempt() makes the copy; match.py compares it as its last attempt and labels the result. Tests: tools/standin_test.py.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import ltcg
from stackargs import Refused, _span, blank, split_list

# match.py runs this pass while this is True.
ENABLED = True

STANDIN = 0x2B7E1516
# numbers that fit the one-byte offset of a lea
SMALL = (0x6B, 0x5D, 0x73, 0x57, 0x3D, 0x2F, 0x67, 0x1B)


def numbers(original):
    """The stand-ins to try for a function with the bytes `original`."""
    return [STANDIN] + [n for n in SMALL if n not in original][:1]


# the words a call can follow; any other word, or a '>', in front of the name makes it a declaration
CALL_AFTER = ('return', 'else', 'do', 'throw', 'co_return', 'co_yield', 'co_await', 'and', 'or', 'not')
ZERO = re.compile(r'^(?:0[uUlL]*|nullptr)$')

HEAD = '''namespace iblis_standin {
template <class T> struct Plain { static_assert(!__is_class(T) && !__is_union(T), "iblis: not a plain parameter"); typedef T type; };
template <class T> struct Plain<T&>;
template <class T> struct Plain<T&&>;
template <int N, class T, class... A> struct At : At<N - 1, A...> {};
template <class T, class... A> struct At<0, T, A...> : Plain<T> {};
template <int N, class F> struct Param;
template <class R> struct Returned { static_assert(!__is_class(R) && !__is_union(R), "iblis: a returned struct can take an argument register"); };
template <int N, class R, class... A> struct Param<N, R(A...)> : At<N, A...>, Returned<R> {};
template <int N, class R, class C, class... A> struct Param<N, R (C::*)(A...)> : At<N, A...>, Returned<R> {};
template <int N, class R, class C, class... A> struct Param<N, R (C::*)(A...) const> : At<N, A...>, Returned<R> {};
}
'''


def wanted(obj, fsym, marker_for):
    """{name the unit calls it by: (callee, `decltype` operand, [(parameter counted as the table does, its place in the source's
    list)])} for the callees of `fsym` with reviewed register arguments: free functions and members with a `this`. Whether a returned
    struct's hidden pointer counts too the compiler says (Returned above)."""
    rev, out = ltcg.reviewed(), {}
    for off, idx, kind in obj.sections[fsym['sec'] - 1]['relocs']:
        sym = obj.symbols[idx]
        callee = marker_for(sym) if kind.startswith('REL32') else None
        params = [p for p in rev.get(callee, ()) if p < 4]
        if not params:
            continue
        name, full = undecorate_base(sym['name']), sym['name']
        if re.match(r'\?\w+@@Y|\w+$', full):
            this, what = 0, '::' + name
        elif re.match(r'\?\w+@(?:\w+@)+@[AEIMQU]E[AB]A', full):
            this, what = 1, '&::' + name
        else:
            continue
        places = [(p, p - this) for p in params if p >= this]
        short_name = name.split('::')[-1]
        if places and out.setdefault(short_name, (callee, what, places))[:2] != (callee, what):
            raise Refused('two functions are called %s' % short_name)
    for name in out:
        if len({s['name'] for s in obj.symbols.values() if s['type'] == 0x20 and undecorate_base(s['name']).split('::')[-1] == name}) != 1:
            raise Refused('two functions are called %s' % name)
    return out


def variant(text, todo, value, c=False):
    """(the preprocessed unit with `value` for each zero, {(callee, parameter): number of zeros replaced}). In C (`c`) there are no
    overloads, constructors or conversions of ours to rule out, only a returned struct: `!` takes no struct, and the
    compiler checks that without evaluating it. A callee declared void needs no such check."""
    code, edits, sites = blank(text), [], {}
    for name, (callee, what, places) in todo.items():
        for m in re.finditer(r'\b%s\b' % re.escape(name), code):
            rest = re.match(r'\s*\(', code[m.end():])
            if not rest:
                raise Refused('%s is used without a call' % name)
            items, close = split_list(code, m.end() + rest.end() - 1)
            if re.match(r'\s*(?:(?:const|noexcept|override|final|try)\b\s*)*[{:]', code[close + 1:]) and not _in_conditional(code, close):
                continue        # its body: compared at its own address, so it can't read the parameter
            before = code[:m.start()].rstrip()
            word = re.search(r'\w*$', before).group(0)
            declares = word and word not in CALL_AFTER or re.search(r'[^-]>$', before)
            for p, place in places:
                if place >= len(items):
                    continue
                a, b = items[place]
                inner = code[a:b].strip()
                while inner.startswith('(') and inner.endswith(')'):
                    inner = inner[1:-1].strip()
                if not ZERO.match(inner):
                    continue
                if any(re.search(r'<[^<>]*$', code[x:y]) for x, y in items[:place]):
                    raise Refused('a template list among the arguments of %s' % name)
                if declares:
                    raise Refused('a zero in something that looks like a declaration of %s' % name)
                if not c:
                    new = '((iblis_standin::Param<%d, decltype(%s)>::type)%s)' % (place, what, value)
                elif re.search(r'(?:^|[;}\n])\s*(?:extern\s+)?void\s+%s\s*\(' % re.escape(name), code):
                    new = '(%s)' % value
                else:
                    new = '(sizeof(!%s) ? %s : 1)' % (text[m.start():close + 1], value)
                edits.append((a, b, new))
                sites[(callee, p)] = sites.get((callee, p), 0) + 1
    edits.sort()
    if any(x[1] > y[0] for x, y in zip(edits, edits[1:])):
        raise Refused('calls inside one another')
    for a, b, new in reversed(edits):
        text = text[:a] + new + text[b:]
    return (text if c else HEAD + text), sites


def _in_conditional(code, close):
    """Is the ':' after the call at `close` the one of a ?: (or of a case label), not of a constructor's list?"""
    at = max(code.rfind(c, 0, close) for c in ';{}')
    return re.match(r'\s*:(?!:)', code[close + 1:]) is not None and re.search(r'\?|\bcase\b', code[at + 1:close]) is not None


def size(obj, sym):
    a, b = _span(obj, sym)
    return b - a


def _body(obj, sym):
    """The function's section as the compiler made it, names for its relocations."""
    sec = obj.sections[sym['sec'] - 1]
    return sec['data'], [(off, re.sub(r'^\$LN\d+|^\$L\w*\$?\d+', '$', obj.symbols[i]['name']), obj.symbols[i]['value'] if obj.symbols[i]['sec'] == sym['sec'] else 0, kind)
                         for off, i, kind in sec['relocs']]


def preprocessed(src, tmp):
    """The text of the unit after the preprocessor, by way of a file in the directory `tmp`."""
    pre = os.path.join(tmp, 'unit.i')
    wine = settings().get('runner') == 'wine'
    code, out = run_cl([src], os.path.join(tmp, 'none.obj'), unit_flags(src) + ['/P', '/Fi' + ('Z:' + pre.replace('/', '\\') if wine else pre)])
    if code or not os.path.exists(pre):
        raise Refused('the unit could not be preprocessed')
    return open(pre, encoding='latin-1', newline='').read().replace('\r\n', '\n')


def attempt(src, obj, fsym, marker_for, number=STANDIN):
    """(the object of the copy with `number`, records for the result), or (None, []) when there is nothing to do."""
    todo = wanted(obj, fsym, marker_for)
    if not todo:
        return None, []
    c = '/TC' in unit_flags(src)
    tmp = tempfile.mkdtemp(prefix='standin.', dir=os.path.dirname(os.path.abspath(src)))

    def build(value):
        text, sites = variant(unit, todo, value, c)
        p = os.path.join(tmp, 'copy.cpp')
        open(p, 'w', encoding='latin-1', newline='').write(text)
        o = os.path.join(tmp, 'copy.obj')
        if os.path.exists(o):
            os.remove(o)
        code, out = run_cl([p], o, unit_flags(src))
        if code or not os.path.exists(o):
            said = [l for l in out.splitlines() if 'error' in l]
            raise Refused('the copy does not compile: %s' % (said or ['?'])[0][-200:])
        new = Obj(o)
        fs = [s for s in new.functions() if s['name'] == fsym['name']]
        if len(fs) != 1:
            raise Refused('the function has another name in the copy')
        return new, fs[0], sites
    try:
        unit = preprocessed(src, tmp)
        if not variant(unit, todo, '0', c)[1]:
            return None, []
        same, s0, _ = build('0')
        if _body(same, s0) != _body(obj, obj.symbols[fsym['idx']]):
            raise Refused('the preprocessed unit gives other code than the unit itself')
        new, s1, sites = build('%#x' % number)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    names = {callee: name for name, (callee, _, _) in todo.items()}
    return new, [dict(callee=va_key(c), name=names[c], argument=p + 1, zeros=n, number=number) for (c, p), n in sorted(sites.items())]
