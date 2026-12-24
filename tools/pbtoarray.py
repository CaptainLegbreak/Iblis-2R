"""Drafts a protobuf message's SerializeWithCachedSizesToArray, or an out-of-line WriteMessageNoVirtualToArray<T>.

    python tools/pbtoarray.py <VA> [--ipra | --helpers] [--own] [--try]

<VA> is slot 10 of a generated message's vtable, or a function such a slot calls with (field number, message, target).
Like pbserialize.py this emulates the one function on a made-up message (Unicorn: pip install unicorn) field by field:
the tag it writes gives the number and the wire type, and the writer it calls, or the bytes it writes itself, the type.
Where the has-bits, oneof cases and repeated fields are comes from the message's ByteSize (tools/pbdecode.py).
A field's writer is called where the image calls it and inlined where the image has it inlined; a sub-message's
serializer likewise. --ipra defines the sub-message writers that are called instead of declaring them, so their
registers are known, as LTCG knew them; --helpers only the out-of-line WriteMessageNoVirtualToArrays. --own gives the
class a name of its own. The draft goes to work/<VA>/pbtoarray_draft.cpp; --try compares it in scratch.
"""
import json, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import pbdecode as D, pbserialize as S
from pbdecode import OBJ, STACK, SPAN, member_page, element_array, element_page

FALLBACK, VARINT64, MEMCPY = 0x1409F1CA0, 0x1409F1DD0, 0x1414E2EA0
WRITERS = {0x1406A22E0: 'UInt64', 0x1406A9F70: 'UInt32', 0x1406ACF80: 'Bool', 0x1406A3F40: 'String', 0x1409F2A10: 'Fixed32',
           0x140A19F20: 'Double'}
OUT = 0x40000000
GAP = 0x40                 # how far a call answered here moves the target


class Machine(D.Machine):
    """A function that writes to an array: calls of a field's writer or a message's serializer are recorded."""

    def __init__(self, va, wrapped):
        super().__init__(va)
        self.wrapped = wrapped
        self.uc.mem_map(OUT, 0x10000)
        self.load(FALLBACK, 0x100)
        self.load(VARINT64, 0x180)
        self.text = {i.address: i for i in self.ins}

    number = 1

    def _native(self, t):
        return FALLBACK <= t < FALLBACK + 0x77 or VARINT64 <= t < VARINT64 + 298

    def _code(self, uc, addr, size, data):
        self.steps += 1
        if self.steps > 20000:
            uc.emu_stop()
        elif not (self.va <= addr < self.end or self._native(addr) or addr == D.STOP):
            raise RuntimeError('ran to 0x%X' % addr)

    def _inside(self, i):
        if not i.op_str.startswith('0x'):
            return i.mnemonic == 'jmp' and re.match(r'r\w+$', i.op_str) is not None
        t = int(i.op_str, 16)
        return self.va <= t < self.end or self._native(t)

    def _read(self, uc, access, addr, size, value, data):
        if not (STACK <= addr < STACK + 0x10000 or OUT <= addr < OUT + 0x10000):
            i = self.text.get(uc.reg_read(self.X.UC_X86_REG_RIP))
            self.trace.append(('r', addr, size, i.mnemonic if i else ''))

    def _write(self, uc, access, addr, size, value, data):
        pass

    def run(self):
        """(calls and reads, the bytes written)."""
        uc, X = self.uc, self.X
        uc.mem_write(OUT, b'\xEE' * 0x1000)
        self.trace, self.steps = [], 0
        rsp = STACK + 0x8000 - 8
        self.put(rsp, '<Q', D.STOP)
        uc.reg_write(X.UC_X86_REG_RSP, rsp)
        args = (self.number, OBJ, OUT) if self.wrapped else (OBJ, OUT, 0)
        for r, v in zip((X.UC_X86_REG_RCX, X.UC_X86_REG_RDX, X.UC_X86_REG_R8), args):
            uc.reg_write(r, v)
        pc = self.va
        while pc is not None:
            pc = self._next_call(pc)
        if self.steps > 20000:
            raise ValueError('does not end')
        n = uc.reg_read(X.UC_X86_REG_RAX) - OUT
        if not 0 <= n < 0x1000:
            raise ValueError('returns no target')
        return self.trace[:], bytes(uc.mem_read(OUT, n))

    def _next_call(self, pc):
        uc, X = self.uc, self.X
        self.pending = None
        self.calls = {i.address: i for i in self.ins if i.mnemonic in ('call', 'jmp') and not self._inside(i)}
        h = uc.hook_add(self.U.UC_HOOK_CODE, self._stopper)
        try:
            uc.emu_start(pc, D.STOP)
        except self.U.UcError as e:
            raise ValueError('emulation: %s' % e)
        finally:
            uc.hook_del(h)
        i = self.pending
        if i is None:
            return None
        if not i.op_str.startswith('0x'):
            raise ValueError('an indirect call at 0x%X' % i.address)
        target = int(i.op_str, 16)
        rcx, rdx, r8 = (uc.reg_read(r) for r in (X.UC_X86_REG_RCX, X.UC_X86_REG_RDX, X.UC_X86_REG_R8))
        # a serializer takes the target second and may leave an older one in r8
        at = rcx if target == MEMCPY else max([r for r in (rdx, r8) if OUT <= r < OUT + 0x1000] or [0])
        if not OUT <= at < OUT + 0x1000:
            raise ValueError('0x%X is called without the target' % target)
        self.trace.append(('c', target, rcx, rdx, r8, at - OUT))
        uc.reg_write(X.UC_X86_REG_RAX, at + (0 if target == MEMCPY else GAP))
        if i.mnemonic == 'jmp':
            rsp = uc.reg_read(X.UC_X86_REG_RSP)
            uc.reg_write(X.UC_X86_REG_RSP, rsp + 8)
            back = struct.unpack('<Q', uc.mem_read(rsp, 8))[0]
            return None if back == D.STOP else back
        return i.address + i.size


def varint(b, i):
    v = s = 0
    while True:
        v |= (b[i] & 0x7F) << s
        s += 7
        i += 1
        if b[i - 1] < 0x80:
            return v, i


_CONST = {}


def constant_number(va):
    """The field number a WriteMessageNoVirtualToArray writes whatever it is passed (LTCG propagated the one its callers
    pass, and the callers no longer set ecx), or None when it writes the one it is passed."""
    if va not in _CONST:
        m = Machine(va, True)
        m.uc.mem_write(OBJ, b'\0' * SPAN)
        got = []
        for m.number in (5, 9):
            got.append(varint(m.run()[1], 0)[0] >> 3)
        _CONST[va] = got[0] if got[0] == got[1] else None
        if _CONST[va] is None and got != [5, 9]:
            raise ValueError('0x%X writes field numbers %s for 5 and 9' % (va, got))
    return _CONST[va]


def decode_message(m, d, obj, depth):
    """The fields of the message at obj (its size decoded in d), as the function writes them. The memory around it is set
    up so that the function serializes it."""
    if depth >= D.DEPTH:
        raise ValueError('serializers inlined %d deep' % depth)
    if d['ext']:
        raise ValueError('a message with extensions')
    counts = [f['off'] + 8 for f in d['repeated']]
    cases = [o['case'] for o in d['oneofs']]
    m.uc.mem_write(obj, b'\0' * SPAN)
    tr, b0 = m.run()
    c0 = sum(t[0] == 'c' for t in tr)
    known = set(range(0x10, d['cached'] + 4, 4)) | set(counts) | set(cases) | set(c - 8 for c in counts)

    def reset(bits=()):
        m.uc.mem_write(obj, bytes(0x10) + b''.join(struct.pack('<Q', member_page(depth, o)) for o in range(0x10, SPAN, 8)))
        for w in range(d['nwords']):
            m.put(obj + 0x10 + 4 * w, '<I', sum(1 << b % 32 for b in bits if b // 32 == w))
        m.put(obj + d['cached'], '<I', 0)
        for c in counts + cases:
            m.put(obj + c, '<I', 0)

    def look():
        tr, b = m.run()
        return tr, [t for t in tr if t[0] == 'c'][c0:], b

    def scalar(wire, at, width, mnemonic, start):
        """The type of the value at address at, which this function writes itself from byte start on."""
        if wire == 5:
            return 'Float' if mnemonic.startswith('movs') and mnemonic != 'movsxd' else 'Fixed32'
        if wire == 1:
            return 'Double' if mnemonic.startswith('movs') and mnemonic != 'movsxd' else 'Fixed64'
        if width == 1:
            return 'Bool'

        def written(v):
            m.put(at, '<I' if width == 4 else '<Q', v)
            return varint(look()[2], start)
        if width == 4:
            v, end = written(0xFFFFFFFF)
            return 'Int32' if end - start == 10 else 'UInt32' if end - start == 5 else 'SInt32'
        return 'SInt64' if written(2)[0] == 4 else 'UInt64'

    def field(size, reads, ptr, elements=False):
        """One field from a run that writes only it. size: what its ByteSize says of it."""
        tr, calls, b = look()
        i = len(b0)
        if calls and calls[0][5] == i:
            c = calls[0]
            if len(calls) != 1:
                raise ValueError('more calls behind 0x%X' % c[1])
            number = c[2] & 0xFFFFFFFF
            if c[1] in WRITERS:
                return dict(number=number, kind=WRITERS[c[1]], called=True)
            if c[3] != ptr:
                raise ValueError('a writer at 0x%X (%X %X %X, member %X)' % (c[1], c[2], c[3], c[4], ptr))
            return dict(number=constant_number(c[1]) or number, kind='Message', helper=c[1])
        tag, i = varint(b, i)
        f = dict(number=tag >> 3)
        if tag & 7 != 2:
            if calls or not reads:
                raise ValueError('%d calls, %d reads' % (len(calls), len(reads)))
            return dict(f, kind=scalar(tag & 7, reads[0][1], reads[0][2], reads[0][3], i))
        inner = [t for t in tr if t[0] == 'r' and ptr <= t[1] < ptr + SPAN]
        if size['kind'] == 'message':
            if calls:
                if len(calls) != 1 or calls[0][2] != ptr:
                    raise ValueError('a message written through 0x%X' % calls[0][1])
                return dict(f, kind='Message', direct=calls[0][1])
            sub = size.get('inline') or D.decode(size['callee'])
            fields = decode_message(m, sub, ptr, depth + 1)
            m.uc.mem_write(ptr, b'\0' * SPAN)
            return dict(f, kind='Message', fields=fields, size=sub)
        if size['kind'] == 'string':
            if [c[1] for c in calls] != [MEMCPY]:
                raise ValueError('a string written another way')
            return dict(f, kind='String')
        if not elements or not reads:
            raise ValueError('a length-delimited field')
        i = varint(b, i)[1]
        kind = {'fixed32': 5, 'fixed64': 1}.get(size['kind'], 0)
        return dict(f, packed=True, kind=scalar(kind, reads[0][1], reads[0][2], reads[0][3], i))

    def one(setup, size, what):
        setup()
        tr = look()[0]
        reads = [t for t in tr if t[0] == 'r' and obj + 0x10 <= t[1] < obj + SPAN and t[1] - obj not in known]
        offs = sorted(set(t[1] - obj for t in reads))
        if len(offs) != 1:
            raise ValueError('%s reads %s' % (what, offs))
        off = offs[0]
        f = field(size, reads, member_page(depth, off))
        f['off'] = off
        if f['kind'] == 'Message':
            setup()
            m.put(obj + off, '<Q', 0)
            f['default'] = m.default_of(look()[0])
            if f['default'] is None and what.startswith('case'):
                f['nodefault'] = True     # behind has_x(), a oneof's member is never read from the default instance
            elif f['default'] is None:
                raise ValueError('no default instance for the member at 0x%X' % off)
        return f

    out = []
    for s in d['singular']:
        f = one(lambda: reset([s['index']]), s, 'has-bit %d' % s['index'])
        out.append(dict(f, index=s['index'], sized=s))
    for o in d['oneofs']:
        for s in o['fields']:
            f = one(lambda: (reset(), m.put(obj + o['case'], '<I', s['number'])), s, 'case %d' % s['number'])
            out.append(dict(f, case=o['case'], sized=s))
    for r in d['repeated']:
        reset()
        m.put(obj + r['off'] + 8, '<I', 1)
        m.put(obj + r['off'], '<Q', element_array(depth))
        for k in range(0x10):
            m.put(element_array(depth) + 8 * k, '<Q', element_page(depth, k))
        reads = [t for t in look()[0] if t[0] == 'r' and element_array(depth) <= t[1] < element_array(depth) + SPAN]
        f = field(r, reads, element_page(depth), True)
        out.append(dict(f, off=r['off'], repeated=True, sized=r))
    reset()
    out.sort(key=lambda f: f['number'])
    if len(set(f['number'] for f in out)) != len(out):
        raise ValueError('a field number twice')
    return out


def default_of(fields):
    g = set(f['default'] for f in fields if f.get('default'))
    if len(g) > 1:
        raise ValueError('%d default instances' % len(g))
    return g.pop() if g else None


# ---------------------------------------------------------------- whose size describes an out-of-line writer's message

_CALLERS = None
_SIZE_OF = {}


def size_of_helper(va, seen=()):
    """The decoded ByteSize of T, for the WriteMessageNoVirtualToArray<T> at va: from a caller that writes such a field."""
    global _CALLERS
    if va in _SIZE_OF:
        return _SIZE_OF[va]
    if _CALLERS is None:
        _CALLERS = {}
        for v, cs in json.load(open(os.path.join(ROOT, 'build', 'callgraph.json')))['callees'].items():
            for c in cs:
                _CALLERS.setdefault(int(c, 16), []).append(int(v, 16))

    def find(fields):
        for f in fields:
            if f.get('helper') == va:
                return f['sized'].get('inline') or D.decode(f['sized']['callee'])
            r = find(f['fields']) if f.get('fields') else None
            if r:
                return r
    for caller in _CALLERS.get(va, []):
        if caller in seen:
            continue
        try:
            r = find(decode(caller, seen + (va,))['fields'])
        except (ValueError, RuntimeError):
            continue
        if r:
            _SIZE_OF[va] = r
            return r
    raise ValueError('no caller of 0x%X shows what its message is' % va)


def decode(va, seen=()):
    try:
        size_va, wrapped = S.slots(va, 10)[8], False
        d = D.decode(size_va)
    except ValueError as e:
        if 'of a message vtable' not in str(e):
            raise
        size_va, wrapped = None, True
        d = size_of_helper(va, seen)
    m = Machine(va, wrapped)
    return dict(va=va, size_va=size_va, wrapped=wrapped, size=d, fields=decode_message(m, d, OBJ, 0))


# ---------------------------------------------------------------- the source

WFL, INT = S.WFL, '::google::protobuf::internal::'
METHOD = '::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;'


def body(fields):
    out = []
    for f in fields:
        nm, kind, num = f['name'], f['kind'], f['number']
        t = '.' + f['type'] if kind == 'Message' else kind.lower()
        val = 'this->%s(%s)' % (nm, 'i' if f.get('repeated') else '')
        if kind == 'Message':
            call = '%s(\n        %d, %s, target)' % (f['writer'], num, val)
        else:
            call = '%s%s_Write%sToArray(%d, %s, target)' % (INT, 'WireFormatLite' if f.get('called') else 'Inline', kind, num, val)
        rep = 'repeated' if f.get('repeated') else 'optional'
        if f.get('packed'):
            out += ['  // repeated %s %s = %d [packed = true];' % (t, nm, num), '  if (this->%s_size() > 0) {' % nm,
                    '    target = %sWriteTagToArray(' % WFL, '      %d,' % num, '      %sWIRETYPE_LENGTH_DELIMITED,' % WFL,
                    '      target);', '    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(',
                    '      _%s_cached_byte_size_, target);' % nm, '  }',
                    '  for (int i = 0; i < this->%s_size(); i++) {' % nm,
                    '    target = %sWrite%sNoTagToArray(%s, target);' % (WFL, kind, val), '  }', '']
        elif f.get('repeated'):
            out += ['  // repeated %s %s = %d;' % (t, nm, num), '  for (int i = 0; i < this->%s_size(); i++) {' % nm,
                    '    target = %s;' % call, '  }', '']
        else:
            out += ['  // optional %s %s = %d;' % (t, nm, num), '  if (has_%s()) {' % nm, '    target = %s;' % call, '  }', '']
    out += ['  if (!unknown_fields().empty()) {', '    target = %sWireFormat::SerializeUnknownFieldsToArray(' % INT,
            '        unknown_fields(), target);', '  }', '  return target;']
    return out


def draft(va, ipra=False, own=False):
    r = decode(va)
    out, done = [], {}

    def emit_class(fields, size, cls, method):
        d = dict(size, fields=fields, default=default_of(fields))
        lines = S.class_and_accessors(d, cls, method)
        i = lines.index('private:')
        lines[i:i] = ['    inline int GetCachedSize() const { return _cached_size_; }']
        out.extend(lines)

    def type_name(f, cls):
        c = f['sized'].get('callee')
        return D.class_of(c) if c else '%s_%x%s' % (cls, f['off'], '_%d' % f['number'] if f.get('case') else '')

    def prepare(fields, cls):
        for f in fields:
            if f['kind'] != 'Message':
                continue
            f['type'] = t = type_name(f, cls)
            key = (t, f.get('helper'), f.get('direct'), bool(f.get('fields')))
            if t in done:
                if done[t][0] != key:
                    raise ValueError('message %s is written two ways' % t)
                f['writer'] = done[t][1]
                continue
            f['writer'] = WFL + 'WriteMessageNoVirtualToArray'
            called = f.get('helper') or f.get('direct')
            define = called and (ipra is True or ipra == 'helpers' and f.get('helper'))
            spec = ('uint8* WireFormatLite::WriteMessageNoVirtualToArray<%s>(int field_number, const %s& value, uint8* target)' % (t, t))
            three = ['  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);',
                     '  target = io::CodedOutputStream::WriteVarint32ToArray(value.%s::GetCachedSize(), target);' % t]
            if f.get('fields') or define:
                sub, size = f.get('fields'), f.get('size')
                if define:
                    if f.get('helper'):
                        size = f['sized'].get('inline') or D.decode(f['sized']['callee'])
                        _SIZE_OF[f['helper']] = size
                        sub = decode_message(Machine(called, True), size, OBJ, 0)
                    else:
                        x = decode(called)
                        size, sub = x['size'], x['fields']
                prepare(sub, t)
                emit_class(sub, size, t, '    __forceinline ' + METHOD)
                out.extend(['__forceinline ::google::protobuf::uint8* %s::SerializeWithCachedSizesToArray(' % t,
                            '    ::google::protobuf::uint8* target) const {'] + body(sub) + ['}', ''])
                if define and f.get('direct'):
                    out.extend(['namespace {', '', '// %s::SerializeWithCachedSizesToArray, defined here so its registers are known, as LTCG knew them.' % t,
                                '// 0x%016X' % called,
                                '__declspec(noinline) ::google::protobuf::uint8* Serialize_%X(const %s* value, ::google::protobuf::uint8* target)' % (called, t),
                                '{', '    return value->%s::SerializeWithCachedSizesToArray(target);' % t, '}', '', '}  // namespace', ''])
                    last = '  return Serialize_%X(&value, target);' % called
                else:
                    last = '  return value.%s::SerializeWithCachedSizesToArray(target);' % t
                if define and f.get('helper'):
                    fn = 'WriteMessage_%X' % called
                    out.extend(['namespace google {', 'namespace protobuf {', 'namespace internal {', 'namespace {', '',
                                '// WireFormatLite::WriteMessageNoVirtualToArray<%s>, defined here so its registers are known, as LTCG knew them.' % t,
                                '// 0x%016X' % called,
                                '__declspec(noinline) uint8* %s(int field_number, const %s& value, uint8* target)' % (fn, t), '{',
                                '  target = WireFormatLite::WriteTagToArray(%s, WireFormatLite::WIRETYPE_LENGTH_DELIMITED, target);' % (constant_number(called) or 'field_number'),
                                three[1], last, '}', '', '}  // namespace', '}  // namespace internal', '}  // namespace protobuf',
                                '}  // namespace google', ''])
                    f['writer'] = INT + fn
                else:
                    out.append(D.NS[0] + 'template <>\n__forceinline ' + spec + ' {\n' + '\n'.join(three + [last]) + '\n}\n' + D.NS[1])
            elif f.get('helper'):
                out.extend(['class %s : public ::google::protobuf::Message' % t, '{', '};', ''])
                out.append(D.NS[0] + 'template <>\n' + spec + ';   // 0x%016X\n' % called + D.NS[1])
            else:
                size = f['sized'].get('inline') or D.decode(f['sized']['callee'])
                n = D.registry_name(called)
                emit_class([], size, t, '    %s   // 0x%016X%s' % (
                    METHOD, called, '' if not n or n.endswith('::SerializeWithCachedSizesToArray') else
                    '\n    // iblis: differs this is the message\'s SerializeWithCachedSizesToArray (slot 10 of its vtable), called directly'))
                out.append(D.NS[0] + 'template <>\n__forceinline ' + spec + ' {\n' + '\n'.join(
                    three + ['  return value.%s::SerializeWithCachedSizesToArray(target);' % t]) + '\n}\n' + D.NS[1])
            done[t] = (key, f['writer'])

    cls = 'Message_%X' % va if own or r['wrapped'] else D.class_of(r['size_va'])
    prepare(r['fields'], cls)
    emit_class(r['fields'], r['size'], cls, '    %s%s' % ('__forceinline ' if r['wrapped'] else '', METHOD))
    sig = '::google::protobuf::uint8* %s::SerializeWithCachedSizesToArray(\n    ::google::protobuf::uint8* target) const {' % cls
    if r['wrapped']:
        out += ['__forceinline ' + sig] + body(r['fields']) + ['}', '']
        number = constant_number(va) or 'field_number'
        out += [D.NS[0], 'template <>', '// 0x%016X' % va,
                'uint8* WireFormatLite::WriteMessageNoVirtualToArray<%s>(int field_number, const %s& value, uint8* target)' % (cls, cls), '{',
                '  target = WriteTagToArray(%s, WIRETYPE_LENGTH_DELIMITED, target);%s' % (
                    number, '' if number == 'field_number' else '   // the one its caller passes (LTCG)'),
                '  target = io::CodedOutputStream::WriteVarint32ToArray(value.%s::GetCachedSize(), target);' % cls,
                '  return value.%s::SerializeWithCachedSizesToArray(target);' % cls, '}', '', D.NS[1]]
    else:
        out += ['// 0x%016X' % va, sig] + body(r['fields']) + ['}', '']
    head = ['// %s' % ('WireFormatLite::WriteMessageNoVirtualToArray for a protobuf 2.6 generated message, out of line, with its serializer inlined'
                       if r['wrapped'] else 'A protobuf 2.6 generated message\'s SerializeWithCachedSizesToArray'),
            '// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).']
    head += ['#include "google/protobuf/%s"' % h for h in (
        'io/coded_stream.h', 'message.h', 'unknown_field_set.h', 'wire_format_lite.h', 'repeated_field.h',
        'wire_format_lite_inl.h', 'wire_format_lite_array_ltcg.h', 'wire_format.h')] + ['']
    return '\n'.join(head + out)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) != 1:
        sys.exit(__doc__)
    va = int(args[0], 16)
    text = draft(va, 'helpers' if '--helpers' in sys.argv else '--ipra' in sys.argv, '--own' in sys.argv)
    w = os.path.join(ROOT, 'work', '%X' % va)
    os.makedirs(w, exist_ok=True)
    open(os.path.join(w, 'pbtoarray_draft.cpp'), 'w').write(text)
    print('wrote work/%X/pbtoarray_draft.cpp' % va)
    if '--try' in sys.argv:
        open(os.path.join(w, 'candidate.cpp'), 'w').write(text)
        r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'match.py'), va_key(va), '--scratch'],
                           capture_output=True, text=True)
        print('\n'.join(l for l in r.stdout.splitlines() if 'bodies not compared' not in l)[:1500])


if __name__ == '__main__':
    main()
