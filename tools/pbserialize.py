"""Drafts a protobuf message's SerializeWithCachedSizes(CodedOutputStream*) from its own code.

    python tools/pbserialize.py <VA> [--own] [--try]

<VA> is slot 9 of a generated message's vtable. As tools/pbdecode.py does for sizes, this emulates the one function on
a made-up message (Unicorn: pip install unicorn), one has-bit, one oneof case or one repeated element at a time, and
takes each field's number and wire type from the tag it writes and its type from the writer it calls. Where the
has-bits, oneof cases and repeated fields are comes from the message's ByteSize (slot 8), decoded the same way.
The class takes the name ByteSize gives it and the member names the verified tree has for it (--own: a name of its own).
The draft goes to work/<VA>/pbserialize_draft.cpp; --try copies it to candidate.cpp and compares it in scratch.
"""
import json, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import pbdecode as D
from pbdecode import OBJ, STACK, SPAN, member_page, element_array, element_page

WRITE_RAW = 0x1409F1B30
WRITE_VARINT32, WRITE_VARINT64, WRITE_FIXED64 = 0x1409F1D20, 0x1409F1F00, 0x1409F1BE0
WHOLE = {0x140A02780: 'Fixed32', 0x140A02810: 'Float', 0x140A028B0: 'String', 0x140A02A20: 'StringMaybeAliased',
         0x140A02B90: 'Bytes', 0x140A02D00: 'BytesMaybeAliased'}
OUT, VTBL = 0x40000000, 0x48000000
CTYPE = {'Int32': '::google::protobuf::int32', 'UInt32': '::google::protobuf::uint32', 'SInt32': '::google::protobuf::int32',
         'UInt64': '::google::protobuf::uint64', 'SInt64': '::google::protobuf::int64', 'Bool': 'bool',
         'Fixed32': '::google::protobuf::uint32', 'Fixed64': '::google::protobuf::uint64', 'Float': 'float',
         'Double': 'double'}
WIDTH = {'Bool': 1, 'Int32': 4, 'UInt32': 4, 'SInt32': 4, 'Fixed32': 4, 'Float': 4, 'UInt64': 8, 'SInt64': 8, 'Fixed64': 8,
         'Double': 8}


class Machine(D.Machine):
    """A serializer: calls are recorded with their arguments, virtual ones by slot."""

    def __init__(self, va):
        super().__init__(va)
        uc = self.uc
        for base in (OUT, VTBL):
            uc.mem_map(base, 0x1000)
        for k in range(16):
            self.put(VTBL + 8 * k, '<Q', k)
        self.vt = struct.pack('<Q', VTBL)
        for k in range(len(self.globals)):
            for o in range(0, SPAN, 8):
                uc.mem_write(D.DEF + k * 0x1000000 + SPAN + o // 8 * SPAN, self.vt)
        for o in range(0, SPAN, 8):
            uc.mem_write(member_page(0, o), self.vt)
        for k in range(0x10):
            uc.mem_write(element_page(0, k), self.vt)
        self.text = {i.address: i for i in self.ins}

    def _read(self, uc, access, addr, size, value, data):
        if not (STACK <= addr < STACK + 0x10000):
            i = self.text.get(uc.reg_read(self.X.UC_X86_REG_RIP))
            self.trace.append(('r', addr, size, i.mnemonic if i else ''))

    def run(self):
        self.uc.reg_write(self.X.UC_X86_REG_RDX, OUT)
        self.put(OUT + 8, '<Q', 0)
        self.put(OUT + 0x10, '<I', 0)
        return super().run()[1]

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
        if i.op_str.startswith('0x'):
            target = int(i.op_str, 16)
        else:
            m = re.match(r'qword ptr \[(\w+)(?: \+ (0x[0-9a-f]+|\d+))?\]$', i.op_str)
            if not m:
                raise ValueError('an indirect call at 0x%X' % i.address)
            a = uc.reg_read(getattr(X, 'UC_X86_REG_' + m.group(1).upper())) + int(m.group(2) or '0', 0)
            if not VTBL <= a < VTBL + 0x1000:
                raise ValueError('an indirect call at 0x%X' % i.address)
            target = -((a - VTBL) // 8)
        self.trace.append(('c', target, uc.reg_read(X.UC_X86_REG_RCX), uc.reg_read(X.UC_X86_REG_RDX),
                           uc.reg_read(X.UC_X86_REG_R8)))
        uc.reg_write(X.UC_X86_REG_RAX, 5)      # a cached size, more than the stream has room for
        if i.mnemonic == 'jmp':
            rsp = uc.reg_read(X.UC_X86_REG_RSP)
            uc.reg_write(X.UC_X86_REG_RSP, rsp + 8)
            back = struct.unpack('<Q', uc.mem_read(rsp, 8))[0]
            return None if back == D.STOP else back
        return i.address + i.size


def decode(va, size_va):
    d = D.decode(size_va)
    if d['ext']:
        raise ValueError('a message with extensions')
    m = Machine(va)
    counts = [f['off'] + 8 for f in d['repeated']]
    cases = [o['case'] for o in d['oneofs']]

    def reset(bits=()):
        m.uc.mem_write(OBJ, bytes(0x10) + b''.join(struct.pack('<Q', member_page(0, o)) for o in range(0x10, SPAN, 8)))
        for w in range(d['nwords']):
            m.put(OBJ + 0x10 + 4 * w, '<I', sum(1 << b % 32 for b in bits if b // 32 == w))
        for c in counts + cases:
            m.put(OBJ + c, '<I', 0)

    def value(at, width, mnemonic, calls):
        """The type of a value at address at, from the calls that write it (its tag's call left out)."""
        target = calls[0][1]
        if target == WRITE_FIXED64:
            return 'Double' if mnemonic.startswith('movs') and mnemonic != 'movsxd' else 'Fixed64'
        if target == WRITE_RAW and width == 4:       # WriteLittleEndian32, inlined; the stream has no room here
            return 'Float' if mnemonic.startswith('movs') and mnemonic != 'movsxd' else 'Fixed32'
        if target not in (WRITE_VARINT32, WRITE_VARINT64):
            raise ValueError('a value written by 0x%X' % target)
        if width == 1:
            return 'Bool'

        def written(v):
            m.put(at, '<I' if width == 4 else '<Q', v)
            return [t for t in m.run() if t[0] == 'c'][-1]
        if width == 4:
            if written(0xFFFFFFFF)[1] == WRITE_VARINT64:
                return 'Int32'
            return 'SInt32' if written(2)[3] & 0xFFFFFFFF == 4 else 'UInt32'
        return 'SInt64' if written(2)[3] == 4 else 'UInt64'

    def field(tr, reads, ptr):
        """A field from one run's trace; reads: the reads of its value; ptr: the object a pointer there leads to."""
        calls = [t for t in tr if t[0] == 'c']
        if not calls:
            return None
        first = calls[0]
        if first[1] in WHOLE:
            kind = WHOLE[first[1]]
            if len(calls) != 1:
                raise ValueError('more calls behind a %s' % kind)
            return dict(number=first[2] & 0xFFFFFFFF, kind=kind)
        if first[1] != WRITE_VARINT32:
            raise ValueError('a field starts with a call of 0x%X' % first[1])
        tag = first[3] & 0xFFFFFFFF
        f = dict(number=tag >> 3)
        if tag & 7 == 2 and len(calls) > 1 and calls[1][1] == -11:
            if [c[1] for c in calls] != [WRITE_VARINT32, -11, WRITE_VARINT32, -9] or calls[1][2] != ptr:
                raise ValueError('a message written another way')
            return dict(f, kind='Message')
        if tag & 7 == 2:
            if len(calls) < 3 or calls[1][1] != WRITE_VARINT32:
                raise ValueError('a length-delimited field written another way')
            return dict(f, packed=True, kind=value(reads[0][1], reads[0][2], reads[0][3], calls[2:]))
        if len(calls) != 2 or not reads:
            raise ValueError('%d calls, %d reads' % (len(calls), len(reads)))
        return dict(f, kind=value(reads[0][1], reads[0][2], reads[0][3], calls[1:]), inlined=calls[1][1] == WRITE_RAW)

    known = set(range(0x10, d['cached'] + 4, 4)) | set(counts) | set(cases)

    def one(setup, what):
        setup()
        tr = m.run()
        reads = [t for t in tr if t[0] == 'r' and OBJ + 0x10 <= t[1] < OBJ + SPAN and t[1] - OBJ not in known]
        reads = [r for r in reads if not any(r[1] - OBJ == c - 8 for c in counts)]
        offs = sorted(set(t[1] - OBJ for t in reads))
        if len(offs) > 1:
            raise ValueError('%s reads %s' % (what, offs))
        f = field(tr, reads, member_page(0, offs[0]) if offs else None)
        if f is None:
            raise ValueError('%s writes nothing' % what)
        if not offs:
            raise ValueError('%s reads nothing' % what)
        f['off'] = offs[0]
        if f['kind'] == 'Message':
            if what.startswith('case'):
                f['nodefault'] = True     # behind has_x(), a oneof's member is never read from the default instance
                return f
            setup()
            m.put(OBJ + f['off'], '<Q', 0)
            g = m.default_of(m.run())
            if g is None:
                raise ValueError('no default instance')
            f['default'] = g
        return f

    out = []
    for s in d['singular']:
        f = one(lambda: reset([s['index']]), 'has-bit %d' % s['index'])
        out.append(dict(f, index=s['index']))
    for o in d['oneofs']:
        for s in o['fields']:
            f = one(lambda: (reset(), m.put(OBJ + o['case'], '<I', s['number'])), 'case %d' % s['number'])
            if f['number'] != s['number']:
                raise ValueError('case %d writes field %d' % (s['number'], f['number']))
            out.append(dict(f, case=o['case']))
    for r in d['repeated']:
        reset()
        m.put(OBJ + r['off'] + 8, '<I', 1)
        m.put(OBJ + r['off'], '<Q', element_array(0))
        for k in range(0x10):
            m.put(element_array(0) + 8 * k, '<Q', element_page(0, k))
        tr = m.run()
        reads = [t for t in tr if t[0] == 'r' and element_array(0) <= t[1] < element_array(0) + SPAN]
        f = field(tr, reads, element_page(0))
        if f is None:
            raise ValueError('a repeated field writes nothing')
        out.append(dict(f, off=r['off'], repeated=True))
    defaults = set(f['default'] for f in out if f.get('default'))
    if len(defaults) > 1:
        raise ValueError('%d default instances' % len(defaults))
    out.sort(key=lambda f: f['number'])
    if len(set(f['number'] for f in out)) != len(out):
        raise ValueError('a field number twice')
    return dict(va=va, size_va=size_va, nwords=d['nwords'], cached=d['cached'], fields=out,
                default=defaults.pop() if defaults else None)


# ---------------------------------------------------------------- the source

_MEMBERS = None


def member_names(cls):
    """offset -> name, for the members the verified tree proved in this class."""
    global _MEMBERS
    if _MEMBERS is None:
        _MEMBERS = json.load(open(os.path.join(ROOT, 'build', 'members.json')))
    out = {}
    for name, v in (_MEMBERS.get(cls) or {}).items():
        out.setdefault(v[0], name)
    return out


def class_and_accessors(d, cls, method):
    names = member_names(cls)
    acc, mem = [], []
    for f in d['fields']:
        n = names.get(f['off'], '')
        f['name'] = nm = n[:-1] if re.match(r'\w+_$', n) else 'field_%x' % f['off']
        kind = f['kind']
        if f.get('case'):
            f['name'] = nm = 'case%d' % f['number']
            acc.append('    inline bool has_%s() const { return union_%x_case_ == %d; }' % (nm, f['off'], f['number']))
            store = 'union_%x_.%s_' % (f['off'], nm)
        elif not f.get('repeated'):
            acc.append('    inline bool has_%s() const { return (_has_bits_[%d] & 0x%08xu) != 0; }'
                       % (nm, f['index'] // 32, 1 << f['index'] % 32))
            store = nm + '_'
        text = 'String' in kind or 'Bytes' in kind
        msg = f.get('type', '::google::protobuf::Message')
        if f.get('repeated'):
            t = '::google::protobuf::string' if text else msg if kind == 'Message' else CTYPE[kind]
            ref = 'const %s&' % t if text or kind == 'Message' else t
            acc += ['    inline int %s_size() const { return %s_.size(); }' % (nm, nm),
                    '    inline %s %s(int index) const { return %s_.Get(index); }' % (ref, nm, nm)]
            mem.append((f['off'], 0x18 if '&' in ref else 0x10, '::google::protobuf::Repeated%sField< %s > %s_;'
                        % ('Ptr' if '&' in ref else '', t, nm)))
            if f.get('packed'):
                mem.append((f['off'] + 0x10, 4, 'mutable int _%s_cached_byte_size_;' % nm))
        elif text:
            acc.append('    inline const ::google::protobuf::string& %s() const { return *%s; }' % (nm, store))
            mem.append((f['off'], 8, '::google::protobuf::string* %s_;' % nm, f.get('case')))
        elif kind == 'Message':
            acc.append('    inline const %s& %s() const { return %s; }' % (
                msg, nm, '*' + store if f.get('nodefault') else '%s != NULL ? *%s : *default_instance_->%s' % (store, store, store)))
            mem.append((f['off'], 8, '%s* %s_;' % (msg, nm), f.get('case')))
        else:
            acc.append('    inline %s %s() const { return %s; }' % (CTYPE[kind], nm, store))
            mem.append((f['off'], WIDTH[kind], '%s %s_;' % (CTYPE[kind], nm), f.get('case')))
    acc.append('    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }')
    # a oneof's members share a union, followed by its case where the message has it
    unions = {}
    for x in [x for x in mem if len(x) > 3 and x[3]]:
        unions.setdefault((x[0], x[3]), []).append(x[2])
    mem = [x[:3] for x in mem if not (len(x) > 3 and x[3])]
    for (off, case), ms in unions.items():
        mem += [(off, 8, 'union { %s } union_%x_;' % (' '.join(ms), off)), (case, 4, '::google::protobuf::uint32 union_%x_case_;' % off)]
    out = ['class %s : public ::google::protobuf::Message' % cls, '{', 'public:'] + acc
    if d['default']:
        out.append('    static %s* default_instance_;   // 0x%016X' % (cls, d['default']))
    out += [method, 'private:', '    ::google::protobuf::UnknownFieldSet _unknown_fields_;',
            '    ::google::protobuf::uint32 _has_bits_[%d];' % d['nwords'], '    mutable int _cached_size_;']
    at = d['cached'] + 4
    for off, size, text in sorted(mem):
        if off < at:
            raise ValueError('members overlap at +0x%X' % off)
        if off != (at + min(size, 8) - 1) // min(size, 8) * min(size, 8) if size != 0x18 else off != (at + 7) & ~7:
            out.append('    char aUnknown%03X[0x%X - 0x%X];' % (at, off, at))
        out.append('    %s   // 0x%02X' % (text, off))
        at = off + size
    return out + ['};', '']


WFL = '::google::protobuf::internal::WireFormatLite::'


def body(d):
    out = []
    for f in d['fields']:
        nm, kind, num = f['name'], f['kind'], f['number']
        fn = 'MessageMaybeToArray' if kind == 'Message' else kind
        t = 'message' if kind == 'Message' else re.sub('MaybeAliased', '', kind).lower()
        writer = '::google::protobuf::internal::Inline_Write' + fn if f.get('inlined') else WFL + 'Write' + fn
        if f.get('packed'):
            out += ['  // repeated %s %s = %d [packed = true];' % (t, nm, num), '  if (this->%s_size() > 0) {' % nm,
                    '    %sWriteTag(%d, %sWIRETYPE_LENGTH_DELIMITED, output);' % (WFL, num, WFL),
                    '    output->WriteVarint32(_%s_cached_byte_size_);' % nm, '  }',
                    '  for (int i = 0; i < this->%s_size(); i++) {' % nm,
                    '    %sWrite%sNoTag(' % (WFL, fn), '      this->%s(i), output);' % nm, '  }', '']
        elif f.get('repeated'):
            out += ['  // repeated %s %s = %d;' % (t, nm, num), '  for (int i = 0; i < this->%s_size(); i++) {' % nm,
                    '    %s(' % writer, '      %d, this->%s(i), output);' % (num, nm), '  }', '']
        else:
            out += ['  // optional %s %s = %d;' % (t, nm, num), '  if (has_%s()) {' % nm,
                    '    %s(' % writer, '      %d, this->%s(), output);' % (num, nm), '  }', '']
    out += ['  if (!unknown_fields().empty()) {',
            '    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(', '        unknown_fields(), output);', '  }']
    return out


def slots(va, slot):
    """The vtable that has va in this slot."""
    D.image()
    import pbgen
    pbgen.code(va)
    img, need = pbgen._IMG, struct.pack('<Q', va + pbgen.DUMP_BASE)
    for name, sva, vs, rp, rs in img.secs:
        if name != '.rdata':
            continue
        data = img.d[rp:rp + rs]
        i = data.find(need)
        while i >= 0:
            if i % 8 == 0 and i >= 8 * slot:
                s = [struct.unpack_from('<Q', data, i - 8 * slot + 8 * k)[0] - pbgen.DUMP_BASE for k in range(12)]
                if s[11] == 0x1406A2180:
                    return s
            i = data.find(need, i + 1)
    raise ValueError('0x%X is not slot %d of a message vtable' % (va, slot))


def draft(va, own=False):
    size_va = slots(va, 9)[8]
    d = decode(va, size_va)
    cls = 'Message_%X' % va if own else D.class_of(size_va)
    head = ['// A protobuf 2.6 generated message\'s SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted by',
            '// tools/pbserialize.py from the tags and writers of the original).']
    head += ['#include "google/protobuf/%s"' % h for h in (
        'io/coded_stream.h', 'message.h', 'unknown_field_set.h', 'wire_format_lite.h', 'repeated_field.h',
        'wire_format_lite_inl.h', 'wire_format_lite_ltcg.h', 'wire_format.h')] + ['']
    out = class_and_accessors(d, cls, '    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;')
    out += ['// 0x%016X' % va, 'void %s::SerializeWithCachedSizes(' % cls,
            '    ::google::protobuf::io::CodedOutputStream* output) const {'] + body(d) + ['}', '']
    return '\n'.join(head + out)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) != 1:
        sys.exit(__doc__)
    va = int(args[0], 16)
    text = draft(va, '--own' in sys.argv)
    w = os.path.join(ROOT, 'work', '%X' % va)
    os.makedirs(w, exist_ok=True)
    open(os.path.join(w, 'pbserialize_draft.cpp'), 'w').write(text)
    print('wrote work/%X/pbserialize_draft.cpp' % va)
    if '--try' in sys.argv:
        open(os.path.join(w, 'candidate.cpp'), 'w').write(text)
        r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'match.py'), va_key(va), '--scratch'],
                           capture_output=True, text=True)
        print('\n'.join(l for l in r.stdout.splitlines() if 'bodies not compared' not in l)[:1500])


if __name__ == '__main__':
    main()
