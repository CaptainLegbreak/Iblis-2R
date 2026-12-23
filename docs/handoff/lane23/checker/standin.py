#!/usr/bin/env python3
"""Compare a function whose callee no longer takes one of its register arguments, when our setup of that argument moved others.

LTCG removes the setup of an argument no callee reads (build/ltcg_dropped_args.json), and tools/ltcg.py takes ours out. The
retail compiler scheduled the call without that setup, while ours had one more instruction to place. A zero is the bad case:
`xor r9d, r9d` writes the flags and other constants of the call are built from it (`lea edx, [r9 + 20h]`), so the rest of
the call ends up in another order and taking the xor out doesn't put it back.

This pass compiles a second copy of the unit in which that one argument is a neutral constant, a plain `mov r9d, imm32` that
nothing else in the call is built from. ltcg.strip() then removes it like any setup of a reviewed argument, and the result is
compared byte for byte. The source itself keeps the argument its author passes.

Narrow on purpose:
- only register arguments of the reviewed table (never one only ltcg_prove.py proved);
- only where the plain unit's own setup of the argument is one constant or register move at every such call, so nothing the
  argument would do is lost (a call or a load left out would show in the comparison too);
- the callee is declared in the unit on one line with its address, and called by its name, directly or in a macro;
- every stand-in must be removed again: one left in the code differs from the image, and the comparison fails.

copy_of() writes the copy: a macro of the callee's own name after its declaration, which swaps the argument at each call.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import ltcg, stackargs

VALUE = 0x100


def wanted(obj, fsym, marker_for):
    """{name the unit calls it by: (callee, its reviewed dropped register parameters)} for the callees `fsym` calls."""
    rev, out = ltcg.reviewed(), {}
    for off, idx, kind in obj.sections[fsym['sec'] - 1]['relocs']:
        sym = obj.symbols[idx]
        callee = marker_for(sym) if kind.startswith('REL32') else None
        params = [p for p in rev.get(callee, ()) if p < 4]
        if params:
            name = undecorate_base(sym['name'])
            if '::' in name:
                raise stackargs.Refused('%s is a member' % name)
            out[name] = (callee, sorted(params))
    return out


def copy_of(text, name, params):
    code = stackargs.blank(text)
    found = [m for m in re.finditer(r'^[^\n#=(){};]*\b%s\s*\(' % re.escape(name), code, re.M)
             if re.search(r'[\w*&]\s', m.group(0)[:m.group(0).rindex(name)]) and not re.match(r'\s*return\b', m.group(0))]
    found = [m for m in found if re.match(r'\s*;', code[stackargs.split_list(code, m.end() - 1)[1] + 1:])]
    if len(found) != 1:
        raise stackargs.Refused('%s has %d plain declarations' % (name, len(found)))
    items, close = stackargs.split_list(code, found[0].end() - 1)
    if len(items) <= max(params) or any('...' in code[a:b] for a, b in items):
        raise stackargs.Refused('%s has %d entries' % (name, len(items)))
    args = ['a%d_' % k for k in range(len(items))]
    macro = '#define %s(%s) %s(%s)\n' % (name, ', '.join(args), name, ', '.join(
        '%#x' % VALUE if k in params else '(%s)' % a for k, a in enumerate(args)))
    at = text.index('\n', close) + 1
    while re.match(r'// iblis: differs', text[at:]):
        at = text.index('\n', at) + 1
    return text[:at] + macro + text[at:]


def attempt(src, obj, fsym, marker_for, recs):
    """(the copy's object, its symbol of the function) for the plain pass's removals `recs`, or (None, None)."""
    todo = wanted(obj, fsym, marker_for)
    if not todo or not recs:
        return None, None
    for r in recs:
        if not re.match(r'xor (\w+), \1$|mov \w+, \w+$', r['removed'].strip()):
            raise stackargs.Refused('the setup of argument %d at %s is more than a constant or a register' % (r['argument'], r['at']))
    text = open(src, errors='replace').read()
    for name, (callee, params) in todo.items():
        text = copy_of(text, name, params)
    p = os.path.join(os.path.dirname(os.path.abspath(src)), '%s.standin.%d' % (os.path.splitext(os.path.basename(src))[0], os.getpid()))
    try:
        open(p + '.cpp', 'w').write(text)
        ok, out = compile_unit(p + '.cpp', p + '.obj')
        if not ok:
            raise stackargs.Refused('the copy with the stand-in does not compile')
        new = Obj(p + '.obj')
    finally:
        for ext in ('.cpp', '.obj'):
            if os.path.exists(p + ext):
                os.remove(p + ext)
    fs = [s for s in new.functions() if s['name'] == fsym['name']]
    if len(fs) != 1:
        raise stackargs.Refused('the function has another name in the copy')
    return new, new.symbols[fs[0]['idx']]
