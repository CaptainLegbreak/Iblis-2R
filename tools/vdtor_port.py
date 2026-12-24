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

DUMP_BASE = 0x7FF62C4C0000
MSG = {}      # the image's pointers in .rdata carry the dump's base
PURECALL = 0x1414E0E0C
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
    if 'Base_14167F0C8' in text and os.path.exists(os.path.join(Q, 'matched', v, 'previous1.cpp')):
        text = open(os.path.join(Q, 'matched', v, 'previous1.cpp'), errors='replace').read()   # as protobuf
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
    # a member with an out-of-line destructor, then the base's vtable: class over a polymorphic base
    mc = re.match(r'^(\w+)\(\s*&' + p + r'->\w+\[(0x[0-9A-Fa-f]+|\d+)\]\s*\)\s*;$', rest[0]) if rest else None
    if mc and mc.group(1) in funcs and len(rest) > 1:
        sb = re.match(r'^' + p + r'->\w+\s*=\s*(\w+)\s*;$', rest[1])
        mdef = re.search(r'\b(\w+)\s*\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]\s*;', text[:i])
        if sb and sb.group(1) in marks and [re.sub(r'\w+', 'X', l) for l in rest[2:]] == ['X (X & X)', 'X()->X(X);', 'X X;']:
            off = int(mc.group(2), 0)
            # the member array's own offset in the struct: the line before it is the vtable pointer
            return vt, ('member', funcs[mc.group(1)], 8 + off, marks[sb.group(1)]), name_for(ctype, v)
        return None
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


MESSAGE_LITE_VT = 0x14167F0C8
UNKNOWN_FIELD_SET_DTOR = 0x140A02FE0
# protobuf 2.5/2.6 generated message: slot -> (declaration, default address in Message or None if always generated)
PB_SLOTS = {
    1: ('::std::string GetTypeName() const', 0x1409EFB30),
    2: ('%s* New() const', None),
    3: ('void Clear()', None),
    4: ('bool IsInitialized() const', None),
    5: ('::std::string InitializationErrorString() const', 0x1409EFB90),
    6: ('void CheckTypeAndMergeFrom(const ::google::protobuf::MessageLite& from)', 0x1409EF950),
    7: ('bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)', None),
    8: ('int ByteSize() const', None),
    9: ('void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const', None),
    10: ('::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const', None),
    11: ('int GetCachedSize() const', None),
    12: ('void CopyFrom(const ::google::protobuf::Message& from)', None),
    13: ('void MergeFrom(const ::google::protobuf::Message& from)', None),
    14: ('void DiscardUnknownFields()', 0x1409EFC50),
    15: ('int SpaceUsed() const', 0x1409EFE60),
    16: ('void SetCachedSize(int size) const', None),
    17: ('const ::google::protobuf::Reflection* GetReflection() const', 0x1406A2160),
    18: ('::google::protobuf::Metadata GetMetadata() const', None),
}


def message_slots(img, vt):
    """A full generated message's 19 vtable slots, or None."""
    out = []
    for k in range(19):
        q = struct.unpack('<Q', img.read(vt - BASE + 8 * k, 8))[0] - DUMP_BASE
        if not (BASE <= q < BASE + 0x10000000):
            return None
        out.append(q)
    return out


def unit_message(v, name, mslots):
    """A protobuf 2.x generated message with only scalar fields: ~X() leaves nothing but _unknown_fields_."""
    out = ['// A protobuf 2.x generated message (only scalar fields): the compiler makes its vtable and deleting',
           '// destructor from the class, which the judge compares with the image (tools/vdtor_port.py).',
           '#include "D2R/Allocator.h"', '#include "google/protobuf/message.h"',
           '#include "google/protobuf/unknown_field_set.h"', '',
           'class %s : public ::google::protobuf::Message' % name, '{', 'public:', '    %s();' % name,
           '    virtual ~%s() {}' % name, '']
    for k in range(1, 19):
        decl, default = PB_SLOTS[k]
        if default is not None and mslots[k] == default:
            continue
        out.append('    %s;   // %s' % (decl % name if '%s' in decl else decl, va_key(mslots[k])))
    out += ['', 'private:', '    ::google::protobuf::UnknownFieldSet _unknown_fields_;', '};', '',
            '// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)',
            '%s::%s() {}' % (name, name), '', '// %s thunk vdtor:%s' % (va_key(int(v, 16)), name), '']
    return '\n'.join(out)


def unit_member(v, vt, member, name, slots, bslots, explicit):
    """A class over a polymorphic base, with a member whose destructor is out of line."""
    _, mdtor, moff, bvt = member
    bname, mname = 'Base_%X' % bvt, 'Member_%X' % mdtor
    idx = len(slots) - 1
    out = ['// A compiler-made scalar deleting destructor: the class over its polymorphic base, with a member whose',
           '// destructor is out of line; the compiler makes both vtables and deleting destructors, which the judge',
           '// compares with the image (tools/vdtor_port.py).', '#include "D2R/Allocator.h"', '',
           'struct %s' % mname, '{', '    ~%s();   // %s' % (mname, va_key(mdtor)), '};', '', 'struct %s' % bname, '{']
    for k in range(idx):
        out.append('    virtual void Slot%d() = 0;' % k if bslots[k] == PURECALL else
                   '    virtual void Slot%d();   // %s' % (k, va_key(bslots[k])))
    out += ['    virtual ~%s() {}' % bname, '};', '', 'struct %s : %s' % (name, bname), '{']
    for k in range(idx):
        if slots[k] != bslots[k]:
            out.append('    void Slot%d() override;   // %s' % (k, va_key(slots[k])))
    if moff > 8:
        out.append('    char unk0x08[0x%X];' % (moff - 8))
    out += ['    %s tMember;   // 0x%X' % (mname, moff), '    %s();' % name]
    if explicit:
        out.append('    ~%s() override {}' % name)
    out += ['};', '', '// the constructor makes the compiler emit the vtables and deleting destructors (a helper: not compared)',
            '%s::%s() {}' % (name, name), '', '// %s thunk vdtor:%s' % (va_key(int(v, 16)), name), '']
    return '\n'.join(out)


def unit(v, vt, base, name, slots, explicit, bslots=None):
    if vt is None:
        return unit_outofline(v, base, name)
    if isinstance(base, tuple):
        if base[3] == MESSAGE_LITE_VT and base[1] == UNKNOWN_FIELD_SET_DTOR and base[2] == 8 and len(slots) == 1 \
                and explicit and MSG.get(v):
            return unit_message(v, name, MSG[v])
        return unit_member(v, vt, base, name, slots, bslots, explicit)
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
        if slots and isinstance(base, tuple):
            # the base's slots up to the same index; its own deleting destructor sits where the class's does
            try:
                b = [struct.unpack('<Q', img.read(base[3] - BASE + 8 * k, 8))[0] - DUMP_BASE for k in range(len(slots))]
            except ValueError:
                continue
            if not all(BASE <= x < BASE + 0x10000000 for x in b):
                continue
            base = base + (b,)
        if slots and isinstance(base, tuple) and base[3] == MESSAGE_LITE_VT:
            m = message_slots(img, vt)
            if m:
                MSG[v] = m
        if slots:
            todo.append((v, vt, base, name, slots))
    if a.list:
        for t in todo:
            kind = 'out-of-line' if not t[1] else 'member' if isinstance(t[2], tuple) else 'inline'
            print(t[0], kind, t[3], 'slot', len(t[4]) - 1)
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
            open(path, 'w').write(unit(v, vt, base[:4] if isinstance(base, tuple) else base, name, slots, explicit,
                                       base[4] if isinstance(base, tuple) else None))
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
