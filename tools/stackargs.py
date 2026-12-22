#!/usr/bin/env python3
"""Compare a function whose callee no longer takes one of its stack arguments.

LTCG removes the setup of an argument no callee reads (build/ltcg_dropped_args.json, tools/ltcg.py). When the argument
travels on the stack, the retail compiler scheduled the call without that store, while ours placed the other setups
around it: taking the store out afterwards leaves them in another order. This pass compiles a second copy of the unit
in which the callee is declared and called without that parameter, so the compiler schedules the call as retail did. In
that copy the later stack arguments of the call sit 8 bytes lower than in the original, which keeps the unused slot, so
exactly those stores are moved up by 8, and the result is compared byte for byte like any other.

Narrow on purpose. The pass refuses unless all of this holds:
- the parameter is a stack argument in the reviewed table, never one only ltcg_prove.py proved;
- the callee is only declared in the unit and called by its name: no body, no pointer to it, no default arguments, no
  macro, and every list of the name has the same number of entries;
- the argument in the source is a constant or a plain variable, so nothing it would do is lost;
- for every call of that callee in the function, each later stack argument is one store in the same block, and moving
  it up by 8 keeps its encoding's length.
Nothing else is changed: the frame, the registers and every other instruction are the compiler's own for that copy.

variant() edits the source, shift() moves the stores; match.py runs both as its last attempt and labels the result.
Tests: tools/stackargs_test.py.
"""
import copy, os, re, sys
import capstone
from capstone import x86
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import ltcg

# match.py runs this pass while this is True. The verifier reviewed it, and the owner left the decision to the coordinator, who
# accepted it on Dec 22, 2026.
ENABLED = True

NOT_CODE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
# an argument that does nothing when it isn't evaluated: a literal, a name, null, or a cast of one
PLAIN = re.compile(r'^(?:\(\s*[A-Za-z_][\w\s\*]*\)\s*)*[-~]?\s*\w(?:[\w\.]|->)*$')


class Refused(Exception):
    pass


def blank(text):
    """text with comments and the insides of literals replaced by spaces, offsets kept."""
    def sub(m):
        t = m.group(0)
        if t[0] == '/':
            return re.sub(r'[^\n]', ' ', t)
        return t[0] + 'x' * (len(t) - 2) + t[-1]
    return NOT_CODE.sub(sub, text)


def split_list(code, start):
    """[(begin, end)] of the comma-separated entries of the list whose '(' is at code[start], and the offset of its ')'."""
    depth, at, out = 0, start + 1, []
    for i in range(start, len(code)):
        ch = code[i]
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
            if not depth:
                if code[at:i].strip():
                    out.append((at, i))
                return out, i
        elif ch == ',' and depth == 1:
            out.append((at, i))
            at = i + 1
    raise Refused('an unclosed list')


def variant(text, name, params):
    """(the unit's source with parameters `params` (counted from 0) of the callee `name` left out of its declaration and of
    every call, the number of parameters it had). Raises Refused where that is not a plain edit."""
    code = blank(text)
    edits, counts, declared, called = [], set(), 0, 0
    for m in re.finditer(r'\b%s\b' % re.escape(name), code):
        rest = re.match(r'\s*\(', code[m.end():])
        if not rest:
            raise Refused('%s is used without a call' % name)
        line = code[code.rfind('\n', 0, m.start()) + 1:m.start()]
        if line.lstrip().startswith('#'):
            raise Refused('%s is used in a macro' % name)
        items, close = split_list(code, m.end() + rest.end() - 1)
        entries = [code[a:b].strip() for a, b in items]
        if any(re.search(r'<[^<>]*$', e) for e in entries[:-1]):
            raise Refused('a template list among the arguments of %s' % name)
        counts.add(len(entries))
        if len(entries) <= max(params) or '...' in entries:
            raise Refused('%s has %d entries' % (name, len(entries)))
        after = re.match(r'\s*(\{|:|;|const\b|noexcept\b)?', code[close + 1:]).group(1)
        # a declaration has a type before the name; a call has an operator, a bracket, return or nothing
        before = code[max(code.rfind(c, 0, m.start()) for c in ';{}#') + 1:m.start()].strip()
        declares = bool(re.search(r'[\w\*&>]\s*$', before)) and not re.search(r'(?:\breturn|\belse|\bdo|\bcase|\bthrow)\s*$', before) \
            and '(' not in re.sub(r'\([^()]*\)', '', before) and '=' not in before
        if declares:
            declared += 1
            if after == '{' or after == ':':
                raise Refused('%s has a body in this unit' % name)
            if any('=' in e for e in entries):
                raise Refused('%s has a default argument' % name)
        else:
            called += 1
            for p in params:
                if not PLAIN.match(entries[p]):
                    raise Refused('argument %d of %s is "%s": more than a constant or a name' % (p, name, entries[p]))
        a, b = items[0][0], items[-1][1]
        kept = ','.join(text[x:y] for p, (x, y) in enumerate(items) if p not in params)
        # line breaks stay, so the markers after the lists keep their lines
        edits.append((a, b, kept + '\n' * (text.count('\n', a, b) - kept.count('\n'))))
    if not declared or not called or len(counts) != 1:
        raise Refused('%s: %d declaration(s), %d call(s), lists of %s entries' % (name, declared, called, sorted(counts)))
    edits.sort()
    if any(x[1] > y[0] for x, y in zip(edits, edits[1:])):
        raise Refused('%s: calls inside one another' % name)
    for a, b, new in reversed(edits):
        text = text[:a] + new + text[b:]
    return text, counts.pop()


def shift(obj, fsym, marker_for, callee, params, count):
    """(a copy of obj, notes): in the function `fsym` of the edited copy, the stack arguments of every call of `callee`
    that stood after a parameter left out go back to the slot they have in the original. `count` is the number of
    arguments the callee takes in the original."""
    sec = obj.sections[fsym['sec'] - 1]
    data = bytearray(sec['data'])
    rel = {off: idx for off, idx, kind in sec['relocs'] if kind.startswith('REL32')}
    later = [s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20 and s['value'] > fsym['value']]
    end = min(later) if later else len(data)
    insns = list(ltcg._md().disasm(bytes(data[fsym['value']:end]), fsym['value']))
    starts = {i.operands[0].imm for i in insns if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM
              and not any(o in rel for o in range(i.address, i.address + i.size))}
    left = [p for p in range(count) if p not in params]         # position in the copy -> position in the original
    notes, moved = [], {}
    for k, ins in enumerate(insns):
        idx = rel.get(ins.address + 1) if ins.size == 5 else None
        if idx is None or marker_for(obj.symbols[idx]) != callee:
            continue
        if ins.mnemonic != 'call':
            raise Refused('a tail call')
        for q in range(len(left) - 1, 3, -1):
            if left[q] == q:
                continue
            j = ltcg.setups_before(insns, k, q, starts)
            if j is None:
                raise Refused('no single store of argument %d before the call at +%#x' % (left[q], ins.address - fsym['value']))
            st = insns[j]
            if st.address in moved:
                raise Refused('a store shared by two calls')
            to = 0x20 + 8 * (left[q] - 4)
            if st.disp_size != 1 or to > 0x7F:
                raise Refused('the store at +%#x cannot be moved in place' % (st.address - fsym['value']))
            moved[st.address] = (st.address + st.disp_offset, to, left[q])
        notes.append('+%#x' % (ins.address - fsym['value']))
    if not notes:
        raise Refused('no call of the callee in the function')
    for off, to, _ in moved.values():
        data[off] = to
    new = copy.copy(obj)
    new.sections = [dict(s) for s in obj.sections]
    new.sections[fsym['sec'] - 1]['data'] = bytes(data)
    return new, notes


def wanted(obj, fsym, marker_for):
    """{callee: (the name the unit calls it by, its reviewed dropped stack parameters)} for the callees `fsym` calls."""
    rev = ltcg.reviewed()
    out = {}
    for off, idx, kind in obj.sections[fsym['sec'] - 1]['relocs']:
        sym = obj.symbols[idx]
        callee = marker_for(sym) if kind.startswith('REL32') else None
        params = [p for p in rev.get(callee, ()) if p >= 4]
        if not params:
            continue
        name = undecorate_base(sym['name'])
        # a member's `this` and a returned struct's hidden pointer count as arguments but aren't in the source's list
        # (?A to ?D: plain, const, volatile, both); an extern "C" name doesn't say what is returned
        if '::' in name or not sym['name'].startswith('?') or re.search(r'@@Y.\?[ABCD][UVT]', sym['name']):
            raise Refused("the source's list of %s may not count its arguments" % name)
        if out.setdefault(callee, (name, sorted(params)))[0] != name:
            raise Refused('two names for %s' % va_key(callee))
    return out


def attempt(src, obj, fsym, marker_for):
    """The object of the unit compiled without the dropped stack parameters of the callees `fsym` calls, their later stack
    arguments moved back up, and one record per callee and parameter for the result: (obj, its symbol of the function,
    records), or (None, None, []) when there is nothing to do."""
    todo = wanted(obj, fsym, marker_for)
    if not todo:
        return None, None, []
    text, counts = open(src, errors='replace').read(), {}
    for callee, (name, params) in todo.items():
        text, counts[callee] = variant(text, name, params)
    base = os.path.splitext(os.path.basename(src))[0]
    # beside the source, so its includes and options are found as they are for the source itself
    p = os.path.join(os.path.dirname(os.path.abspath(src)), '%s.stackargs.%d' % (base, os.getpid()))
    try:
        open(p + '.cpp', 'w').write(text)
        ok, out = compile_unit(p + '.cpp', p + '.obj')
        if not ok:
            raise Refused('the copy without the argument does not compile')
        new = Obj(p + '.obj')
    finally:
        for ext in ('.cpp', '.obj'):
            if os.path.exists(p + ext):
                os.remove(p + ext)
    fs = [s for s in new.functions() if s['name'] == fsym['name']]
    if len(fs) != 1:
        raise Refused('the function has another name in the copy')
    recs = []
    for callee, (name, params) in todo.items():
        new, calls = shift(new, new.symbols[fs[0]['idx']], marker_for, callee, params, counts[callee])
        recs += [dict(at=', '.join(calls), callee=va_key(callee), name=name, argument=p + 1, stack=True,
                      removed='nothing: the call was compiled without this stack argument', bytes='') for p in params]
    return new, new.symbols[fs[0]['idx']], recs
