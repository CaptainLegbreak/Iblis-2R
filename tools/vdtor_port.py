"""Hand-written deleting destructors to real classes (owner side).

A verified unit whose function is a compiler-made scalar deleting destructor, written by hand as a vtable store, an
optional call to the base's out-of-line destructor and a free through the game's allocator, becomes what Blizzard
wrote: the class (over its polymorphic base when there is one), a constructor the compiler emits the vtable from,
and '// 0xVA thunk vdtor:<Class>'. The judge then compares the compiler's vtable and deleting destructor with the
image. Each form is tried in turn and a unit changes only when one is EQUAL; the old source is kept as
previous<n>.cpp and the change recorded in result.json "reworks" (tools/modernize.py apply).

    python tools/vdtor_port.py --list          # the units it would try
    python tools/vdtor_port.py [--limit N] [--commit]
"""
import argparse, json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

DUMP_BASE = 0x7FF62C4C0000      # the image's pointers in .rdata carry the dump's base
PURECALL = 0x14156F44C
MARK = re.compile(r'^.*\b(\w+)\s*(?:\[\s*\])?\s*;\s*//\s*0x([0-9A-Fa-f]{16})', re.M)
FUNC = re.compile(r'^\s*[\w:<>*&\s]+?\b(\w+)\s*\(([^)]*)\)\s*;\s*//\s*0x([0-9A-Fa-f]{16})', re.M)


def vtable_slots(img, va, upto):
    out = []
    for i in range(64):
        q = struct.unpack('<Q', img.read(va - BASE + 8 * i, 8))[0] - DUMP_BASE
        out.append(q)
        if q == upto:
            return out
        if not (BASE <= q < BASE + 0x10000000):
            return None
    return None


def parse(v):
    """(vtable VA, base destructor VA or None, class name) for a simple hand-written deleting destructor, or None."""
    text = open(os.path.join(Q, 'matched', v, 'candidate.cpp'), errors='replace').read()
    if 'thunk vdtor' in text or 'nFlags & 4' in text or 'nFlags' not in text:
        return None
    marks = {m.group(1): int(m.group(2), 16) for m in MARK.finditer(text)}
    funcs = {m.group(1): int(m.group(3), 16) for m in FUNC.finditer(text)}
    i = text.rfind('// 0x%016X' % int(v, 16))
    if i < 0:
        return None
    body = text[i:]
    m = re.search(r'\n\s*(\w+)\s*\*\s*\w+\s*\(\s*\w+\s*\*\s*(\w+)\s*,\s*unsigned\s+int\s+(\w+)\s*\)\s*\{(.*)\}\s*$', body, re.S)
    if not m:
        return None
    ctype, p, flags, inner = m.group(1), m.group(2), m.group(3), m.group(4)
    lines = [l.strip() for l in inner.splitlines() if l.strip() not in ('', '{', '}') and not l.strip().startswith('//')]
    # an out-of-line destructor, then the free: X's destructor is not inline, so ??_G only calls it
    d = re.match(r'^(\w+)\(\s*(?:(?:static|reinterpret)_cast<[\w\s*]+>\(\s*)?' + p + r'\s*\)?\s*\)\s*;$',
                 lines[0] if lines else '')
    if d and d.group(1) in funcs:
        tail = ' '.join(lines[1:])
        calls = set(re.findall(r'(\w+)\s*\(', tail)) - {'if', 'Free', 'reinterpret_cast', 'static_cast', 'GetAllocator'}
        helpers = {f.group(1) for f in re.finditer(r'inline\s+[\w:]+\s*\*\s*(\w+)\s*\(\s*\)', text)}
        if not lines[1].startswith('if (' + flags + ' & 1)') or calls - helpers \
                or not re.search(r'->\s*Free\s*\(\s*(?:\w+_cast<[\w\s*]+>\()?\s*' + p + r'\s*\)?\s*\)', tail):
            return None
        return None, funcs[d.group(1)], name_for(ctype, v)
    st = re.match(r'^' + p + r'->\w+\s*=\s*(\w+)\s*;$', lines[0] if lines else '')
    if not st or st.group(1) not in marks:
        return None
    vt = marks[st.group(1)]
    rest = lines[1:]
    base = None
    b = re.match(r'^(\w+)\(\s*(?:\([^)]*\))?\s*' + p + r'\s*\)\s*;$', rest[0]) if rest else None
    if b and b.group(1) in funcs:
        base = funcs[b.group(1)]
        rest = rest[1:]
    shape = [re.sub(r'\w+', 'X', l) for l in rest]
    if shape not in (['X (X & X)', 'X()->X(X);', 'X X;'],):
        return None
    if not re.search(r'->\s*Free\s*\(\s*' + p + r'\s*\)', inner):
        return None
    return vt, base, name_for(ctype, v)


def name_for(ctype, v):
    return ctype if re.search(r'_[0-9A-F]{9}$', ctype) else 'Object_%s' % v


def unit_outofline(v, dtor, name):
    """A class whose destructor is out of line: its deleting destructor calls it, then frees."""
    return '\n'.join([
        '// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the',
        '// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).',
        '#include "D2R/Allocator.h"', '',
        'struct %s' % name, '{', '    %s();' % name, '    virtual ~%s();   // %s' % (name, va_key(dtor)), '};', '',
        '// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)',
        '%s::%s() {}' % (name, name), '', '// %s thunk vdtor:%s' % (va_key(int(v, 16)), name), ''])


def unit(v, vt, base, name, slots, explicit):
    if vt is None:
        return unit_outofline(v, base, name)
    out = ['// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,',
           '// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).',
           '#include "D2R/Allocator.h"', '']
    before = slots[:-1]
    bname = 'Object_%s' % hex(base)[2:].upper() if base else None
    virt = []
    for k, s in enumerate(before):
        if s == PURECALL:
            virt.append('    virtual void Slot%d() = 0;' % k)
        else:
            virt.append('    virtual void Slot%d();   // %s' % (k, va_key(s)))
    if base:
        out += ['struct %s' % bname, '{'] + virt + ['    virtual ~%s();   // %s' % (bname, va_key(base)), '};', '']
        out += ['struct %s : %s' % (name, bname), '{', '    %s();' % name]
        if explicit:
            out.append('    ~%s() override {}' % name)
    else:
        out += ['struct %s' % name, '{'] + virt + ['    %s();' % name]
        out.append('    virtual ~%s() {}' % name if explicit else '    virtual ~%s() = default;' % name)
    out += ['};', '', '// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)',
            '%s::%s() {}' % (name, name), '', '// %s thunk vdtor:%s' % (va_key(int(v, 16)), name), '']
    return '\n'.join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--commit', action='store_true')
    ap.add_argument('--only', nargs='*', help='these VAs only')
    a = ap.parse_args()
    img = Image(settings()['image'])
    todo = []
    for v in sorted(os.listdir(os.path.join(Q, 'matched'))):
        try:
            p = parse(v)
        except (OSError, ValueError):
            continue
        if not p:
            continue
        vt, base, name = p
        try:
            slots = vtable_slots(img, vt, int(v, 16)) if vt else [int(v, 16)]
        except ValueError:
            continue
        if slots:
            todo.append((v, vt, base, name, slots))
    if a.list:
        for t in todo:
            print(t[0], hex(t[1]) if t[1] else 'out-of-line', hex(t[2]) if t[2] else '-', t[3], 'slot', len(t[4]) - 1)
        print(len(todo), 'units')
        return
    if a.only:
        todo = [t for t in todo if t[0] in a.only]
    if a.limit:
        todo = todo[:a.limit]
    import match
    argv, sys.argv = sys.argv, sys.argv[:1]      # modernize parses its own command line on import
    import modernize
    sys.argv = argv
    done, stats = [], {}
    for v, vt, base, name, slots in todo:
        d = os.path.join(WORK, '_vdtor', v)
        os.makedirs(d, exist_ok=True)
        path = os.path.join(d, 'candidate.cpp')
        tried = []
        for explicit in ((True,) if vt is None else (True, False)):
            open(path, 'w').write(unit(v, vt, base, name, slots, explicit))
            r = match.run(va_key(int(v, 16)), path, img, log=False)
            tried.append((r['status'], (r.get('problems') or [''])[-1 if r['status'] == 'INCONSISTENT' else 0]))
            if r['status'] == 'EQUAL':
                done.append((v, ['real class: compiler-made deleting destructor (thunk vdtor)']))
                break
        order = ['EQUAL', 'INCONSISTENT', 'DIFF', 'COMPILE_ERROR', 'REJECTED']
        st, why = min(tried, key=lambda t: order.index(t[0]) if t[0] in order else 9)
        r = dict(problems=[why])
        stats[st] = stats.get(st, 0) + 1
        print(v, st, '' if st == 'EQUAL' else (r.get('problems') or [''])[0][:150], flush=True)
    print(stats, len(done), 'to apply')
    if a.commit and done:
        for i in range(0, len(done), 50):
            b = done[i:i + 50]
            commit_and_push(['queue/matched'], 'vdtor_port: %d deleting destructors as real classes\n\n'
                            'Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\n'
                            'Claude-Session: https://claude.ai/code/session_01KanVaf5hfjJtQFaTxBztTZ' % len(b),
                            lambda b=b: modernize.apply(b, '_vdtor'), tries=40)


if __name__ == '__main__':
    main()
