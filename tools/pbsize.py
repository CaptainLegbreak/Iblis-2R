"""Drafts a protobuf message's ByteSize as protoc 2.6.1 generates it, from the message's verified parser.

    python tools/pbsize.py <VA> [--try]

<VA> is a ByteSize: slot 8 of a generated message's vtable. Its parser (slot 7) gives the class: the verified unit, or pbgen.py's draft of
the parser when that unit has none (fields, members, has-bits) and the field comments pbgen.py wrote (label, type, name, number). The draft goes
to work/<VA>/pbsize_draft.cpp; --try also copies it to candidate.cpp and compares it in scratch.

ByteSize visits the singular fields in has-bit order, in groups of eight (one test of the has-bit word per group),
then the repeated ones, then the unknown fields (WireFormat::ComputeUnknownFieldsSize, whose out-of-line copy
google/protobuf/wire_format_ltcg.h defines so the compiler knows the registers it keeps), and stores the total in
_cached_size_. Covered: singular scalars, enums, strings, bytes and messages, repeated strings and messages. A
message field's ByteSize (called directly, as MessageSizeNoVirtual does) and the class's default instance (read by
the field's accessor when the field is null) are taken from the image's ByteSize, in field order. A has-bit the
parser's unit does not show (a message field's, set inside an out-of-line mutable accessor) is taken from
field-number order, which must agree with every bit the unit does show.
"""
import contextlib, io, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import pbgen

SLOT_BYTESIZE = 8

SIZEFN = {'int32': 'Int32Size', 'int64': 'Int64Size', 'uint32': 'UInt32Size', 'uint64': 'UInt64Size',
          'sint32': 'SInt32Size', 'sint64': 'SInt64Size', 'enum': 'EnumSize',
          'string': 'StringSize', 'bytes': 'BytesSize'}
FIXED = {'bool': 1, 'fixed32': 4, 'sfixed32': 4, 'float': 4, 'fixed64': 8, 'sfixed64': 8, 'double': 8}
CTYPE = {'int32': '::google::protobuf::int32', 'int64': '::google::protobuf::int64',
         'uint32': '::google::protobuf::uint32', 'uint64': '::google::protobuf::uint64',
         'sint32': '::google::protobuf::int32', 'sint64': '::google::protobuf::int64',
         'bool': 'bool', 'fixed32': '::google::protobuf::uint32', 'sfixed32': '::google::protobuf::int32',
         'float': 'float', 'fixed64': '::google::protobuf::uint64', 'sfixed64': '::google::protobuf::int64',
         'double': 'double'}

FIELD = re.compile(r'^\s*// (optional|repeated|required) (enum \w+|\S+) (\w+) = (\d+)( \[packed = true\])?;', re.M)
HASBIT = re.compile(r'inline void set_has_(\w+)\(\) \{ _has_bits_\[(\d+)\] \|= 0x([0-9a-fA-F]+)u; \}')
CLASS = re.compile(r'(?:// the message whose vtable[^\n]*\n)?class (\w+) : public ::google::protobuf::Message\n\{.*?\n\};\n',
                   re.S)


def vtable(va):
    """The vtable (its first 12 slots) whose ByteSize slot is va."""
    pbgen.code(va)
    img = pbgen._IMG
    needle = struct.pack('<Q', va + pbgen.DUMP_BASE)
    for name, sva, vs, rp, rs in img.secs:
        if name != '.rdata':
            continue
        data = img.d[rp:rp + rs]
        i = data.find(needle)
        while i >= 0:
            if i % 8 == 0 and i >= 8 * SLOT_BYTESIZE:
                vt = i - 8 * SLOT_BYTESIZE
                slots = [struct.unpack_from('<Q', data, vt + 8 * k)[0] - pbgen.DUMP_BASE for k in range(12)]
                if slots[11] == 0x1406A2180 or all(BASE <= s < BASE + 0x10000000 for s in slots):
                    return slots
            i = data.find(needle, i + 1)
    raise ValueError('0x%X is not slot %d of a message vtable' % (va, SLOT_BYTESIZE))


LIBRARY_CALLS = {0x1409F1FB0, 0x1409F32A0, 0x1409F26D0}


def image_refs(va):
    """The direct call targets (outside the protobuf library) and the .data qwords ByteSize loads, in order."""
    calls, loads = [], []
    code = pbgen.disasm(va)
    for k, (addr, mn, ops) in enumerate(code):
        if mn == 'call' and ops.startswith('0x'):
            t = int(ops, 16)
            if t not in LIBRARY_CALLS:
                # MessageSizeNoVirtual: the varint size of the length follows; without it the callee is not a
                # ByteSize (an out-of-line MessageSizeNoVirtual, 0x140CEDB10)
                if not any(m2 == 'cmp' and o2.endswith(', 0x80') for _, m2, o2 in code[k + 1:k + 4]):
                    t = -t
                calls.append(t)
        m = re.match(r'\w+, qword ptr \[rip ([+-]) (0x[0-9a-f]+)\]$', ops)
        if mn == 'mov' and m and k + 1 < len(code):
            d = int(m.group(2), 16)
            loads.append(code[k + 1][0] + (d if m.group(1) == '+' else -d))
    return calls, loads


def verified_unit(va):
    for q in ('matched', 'submitted'):
        p = os.path.join(ROOT, 'queue', q, '%X' % va, 'candidate.cpp')
        if os.path.exists(p):
            return p
    return None


def draft(va, hoist=None):
    slots = vtable(va)
    parser = slots[7]
    path = verified_unit(parser)
    src = open(path).read() if path else ''
    m = CLASS.search(src)
    if not m or not FIELD.search(src[m.end():]):
        # not verified yet, or a unit without the generated class (an older C-style port): pbgen.py's draft of the
        # parser has the class and the fields; the compare of this ByteSize is what proves them
        try:
            with contextlib.redirect_stdout(io.StringIO()):
                pbgen.generate(parser)
        except ValueError as e:
            raise ValueError('no class for the parser 0x%X: %s' % (parser, e))
        src = open(os.path.join(ROOT, 'work', '%X' % parser, 'pbgen_draft.cpp')).read()
        m = CLASS.search(src)
        if not m:
            raise ValueError('no generated message class in the draft of 0x%X' % parser)
    cls, block = m.group(1), m.group(0)
    head = src[:m.start()]

    bits = {}
    for nm, word, mask in HASBIT.findall(block):
        b = int(mask, 16)
        if b & (b - 1):
            raise ValueError('set_has_%s sets more than one bit' % nm)
        bits[nm] = int(word) * 32 + b.bit_length() - 1
    fields = []
    for lab, t, nm, num, packed in FIELD.findall(src[m.end():]):
        kind = 'enum' if t.startswith('enum ') else t
        fields.append(dict(label=lab, type=t, kind=kind, name=nm, number=int(num), packed=bool(packed)))
    if not fields and '_has_bits_' in block:
        raise ValueError('no field comments in the parser unit')

    singular = [f for f in fields if f['label'] != 'repeated']
    repeated = [f for f in fields if f['label'] == 'repeated']
    # protoc numbers the has-bits by declaration order, repeated fields included; where the parser's unit does not
    # show a field's bit (a message field, set inside an out-of-line mutable accessor), take declaration order to be
    # field-number order, which must then agree with every bit the unit does show
    if any(f['name'] not in bits for f in singular):
        rank = {f['name']: i for i, f in enumerate(sorted(fields, key=lambda f: f['number']))}
        if any(rank[n] != b for n, b in bits.items() if n in rank):
            raise ValueError('field %s has no has-bit in the parser unit, and the shown bits do not follow the field '
                             'numbers' % next(f['name'] for f in singular if f['name'] not in bits))
        for f in singular:
            bits.setdefault(f['name'], rank[f['name']])
    calls, loads = image_refs(va)
    messages = []
    for f in singular:
        if f['kind'] not in SIZEFN and f['kind'] not in FIXED:
            if f['type'] == 'message' or not re.match(r'\w+$', f['type']) \
                    or not re.search(r'\b(%s|void)\* %s_;' % (f['type'], f['name']), block):
                raise ValueError('field %s: type %s not covered' % (f['name'], f['type']))
            f['kind'] = 'message'
            f['void'] = bool(re.search(r'\bvoid\* %s_;' % f['name'], block))
            messages.append(f)
        f['index'] = bits[f['name']]
    for f in repeated:
        if f['kind'] in ('string', 'bytes'):
            if not re.search(r'inline int %s_size\(\) const' % f['name'], block):
                raise ValueError('repeated field %s has no %s_size() in the class' % (f['name'], f['name']))
        elif re.match(r'\w+$', f['type']) and f['kind'] not in SIZEFN and f['kind'] not in FIXED \
                and re.search(r'RepeatedPtrField_140131720 %s_;' % f['name'], block):
            f['kind'] = 'message'
        else:
            raise ValueError('repeated field %s: type %s not covered' % (f['name'], f['type']))
    singular.sort(key=lambda f: f['index'])
    repeated.sort(key=lambda f: f['number'])

    # message fields: their ByteSize calls in field order, and the class's default instance
    messages = [f for f in singular if f['kind'] == 'message'] + [f for f in repeated if f['kind'] == 'message']
    default = None
    if messages:
        if len(calls) != len(messages):
            raise ValueError('%d message fields but %d calls in the image' % (len(messages), len(calls)))
        if any(f['label'] != 'repeated' for f in messages):
            if len(set(loads)) != 1:
                raise ValueError('message fields, but the image loads %d globals' % len(set(loads)))
            default = loads[0]
            nsing = sum(f['label'] != 'repeated' for f in messages)
            ngroups = len(set(f['index'] // 8 for f in messages if f['label'] != 'repeated'))
            # Two or more message fields: LTCG knew no ByteSize writes default_instance_, so the image reads it once
            # ahead of the has-bit tests (per group of eight, or once for the function) where protoc's accessors
            # would read it at each field. A local read at that place says the same thing.
            if hoist is None:
                hoist = 'none' if len(loads) >= nsing else 'group' if len(loads) >= ngroups else 'top'
        subs = {}
        for f, c in zip(messages, calls):
            if subs.setdefault(f['type'], c) != c:
                raise ValueError('message type %s is sized by two functions' % f['type'])
        if any(c < 0 for c in calls) and any(re.search(r'\br(9|10|11)d?\b', o) for _, _, o in pbgen.disasm(va)):
            # the image keeps a value in r9-r11 across the out-of-line MessageSizeNoVirtual: LTCG knew its
            # registers, which a declaration does not give (0x141192F30)
            raise ValueError('an out-of-line MessageSizeNoVirtual, and the image keeps values in r9-r11 (LTCG)')
        for t, c in subs.items():
            if c < 0:
                # an out-of-line MessageSizeNoVirtual<t> (its ByteSize inlined into it, 0x1406EAF60): declare
                # that specialization, so the call stays a call
                fwd = re.search(r'^class %s;\n' % t, head, re.M)
                if not fwd:
                    raise ValueError('message type %s is not a forward declaration in the parser unit' % t)
                spec = ('namespace google {\nnamespace protobuf {\nnamespace internal {\n'
                        'template <>\nint WireFormatLite::MessageSizeNoVirtual<%s>(const %s& value);   // 0x%016X\n'
                        '}  // namespace internal\n}  // namespace protobuf\n}  // namespace google\n' % (t, t, -c))
                head = head[:fwd.end()] + spec + head[fwd.end():]
                continue
            fwd = re.search(r'^class %s;\n' % t, head, re.M)
            if not fwd and re.search(r'^class %s\b[^;]*\{' % t, head, re.M):
                if re.search(r'int ByteSize\(\) const;', head[re.search(r'^class %s\b' % t, head, re.M).start():]
                             .split('};')[0]):
                    continue
                raise ValueError('message type %s is defined in the parser unit without ByteSize' % t)
            if not fwd:
                raise ValueError('message type %s is not a forward declaration in the parser unit' % t)
            head = head[:fwd.start()] + ('class %s : public ::google::protobuf::Message\n{\npublic:\n'
                                         '    int ByteSize() const;   // 0x%016X\n};\n' % (t, c)) + head[fwd.end():]

    # a type sized inline at more than one place: our inliner keeps one of the sites a call to the shared
    # instantiation, where the image has every site inlined
    if messages:
        spec = ''
        for t, c in subs.items():
            if c > 0 and sum(f['type'] == t for f in messages) > 1:
                spec += ('template <>\n__forceinline int WireFormatLite::MessageSizeNoVirtual<%s>(const %s& value) {\n'
                         '  return LengthDelimitedSize(value.%s::ByteSize());\n}\n' % (t, t, t))
        if spec:
            at = re.search(r'\n(?=// the message whose vtable)', head) or re.search(r'\Z', head)
            head = (head[:at.start()] + '\n\nnamespace google {\nnamespace protobuf {\nnamespace internal {\n' + spec
                    + '}  // namespace internal\n}  // namespace protobuf\n}  // namespace google\n' + head[at.start():])

    # what only the parser uses (its readers, the repeated fields' Add, add_x()) stays in its unit: ByteSize needs
    # none of it, and a declaration that has drifted from its callee's verified one would fail the consistency check
    head = re.sub(r'^[^\n]*\((?:::google::protobuf::io::CodedInputStream\* input|RepeatedPtrField_140131720\* pField)'
                  r'[^\n]*\);[^\n]*\n(?://\s*iblis: differs[^\n]*\n)?', '', head, flags=re.M)
    block = re.sub(r'^    inline [^\n]*\badd_\w+\(\) \{[^\n]*\}\n', '', block, flags=re.M)

    # the class: ByteSize, the parser's address, and the accessors ByteSize reads
    adds = ['    int ByteSize() const;']
    getters = []
    for f in singular:
        nm, word, bit = f['name'], f['index'] // 32, f['index'] % 32
        getters.append('    inline bool has_%s() const { return (_has_bits_[%d] & 0x%08xu) != 0; }' % (nm, word, 1 << bit))
        if f['kind'] in ('string', 'bytes'):
            if not re.search(r'const ::google::protobuf::string& %s\(\) const' % nm, block):
                getters.append('    inline const ::google::protobuf::string& %s() const { return *%s_; }' % (nm, nm))
        elif f['kind'] == 'message':
            hoisted = hoist in ('group', 'top')
            inst = 'default_instance' if hoisted else 'default_instance_'
            getters.append('    inline const %s& %s(%s) const {' % (f['type'], nm, 'const %s* default_instance' % cls if hoisted else ''))
            if f.get('void'):
                # the parser's unit declares the member void*
                getters.append('      return %s_ != NULL ? *static_cast<const %s*>(%s_) : *static_cast<const %s*>('
                               '%s->%s_);' % (nm, f['type'], nm, f['type'], inst, nm))
            else:
                getters.append('      return %s_ != NULL ? *%s_ : *%s->%s_;' % (nm, nm, inst, nm))
            getters.append('    }')
        elif f['kind'] == 'enum':
            et = f['type'].split()[1]
            getters.append('    inline %s %s() const { return %s_; }' % (et, nm, nm))
        elif f['kind'] in CTYPE:
            if f['kind'] not in FIXED:
                getters.append('    inline %s %s() const { return %s_; }' % (CTYPE[f['kind']], nm, nm))
    for f in repeated:
        if f['kind'] == 'message':
            nm = f['name']
            getters += ['    inline int %s_size() const { return %s_.nSize; }' % (nm, nm),
                        '    inline const %s& %s(int index) const {' % (f['type'], nm),
                        '      return *static_cast<const %s*>(%s_.ppElements[index]);' % (f['type'], nm),
                        '    }']
    getters.append('    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }')
    block = re.sub(r'^\s*int ByteSize\(\) const;[^\n]*\n', '', block, flags=re.M)
    block, n = re.subn(r'(    bool MergePartialFromCodedStream\(::google::protobuf::io::CodedInputStream\* input\);)[^\n]*',
                       lambda mm: '%s   // 0x%016X\n%s' % (mm.group(1), parser, '\n'.join(adds)), block, count=1)
    if not n:
        # an older parser unit names the parser sub_<VA>: ByteSize goes with the accessors
        getters[:0] = adds
    if default is not None:
        getters.append('    static %s* default_instance_;   // 0x%016X' % (cls, default))
    block = block.replace('public:\n', 'public:\n' + '\n'.join(getters) + '\n', 1)

    head = re.sub(r'^// A protobuf 2\.6 generated message:.*?\n(?://[^\n]*\n)*',
                  '// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py\n'
                  '// from the class in its parser\'s unit, 0x%X).\n' % parser, head, count=1, flags=re.S)
    for inc in ('google/protobuf/wire_format_lite_inl.h', 'google/protobuf/wire_format.h',
                'google/protobuf/wire_format_ltcg.h'):
        if '#include "%s"' % inc not in head:
            last = list(re.finditer(r'^#include [^\n]*\n', head, re.M))[-1]
            head = head[:last.end()] + '#include "%s"\n' % inc + head[last.end():]

    out = ['', '// 0x%016X' % va, 'int %s::ByteSize() const {' % cls, '  int total_size = 0;', '']
    msggroups = set(f['index'] // 8 for f in singular if f['kind'] == 'message')
    local = 'const %s* default_instance = default_instance_;' % cls
    if msggroups and hoist == 'top':
        out[-1:] = ['  // read once for the function, as the image does (LTCG)', '  ' + local, '']
    last = -1
    for f in singular:
        i = f['index']
        if last < 0 or i // 8 != last // 8:
            if last >= 0:
                out.append('  }')
            out.append('  if (_has_bits_[%d / 32] & (0xffu << (%d %% 32))) {' % (i, i))
            if hoist == 'group' and i // 8 in msggroups:
                out += ['    // read once for the group, as the image does (LTCG)', '    ' + local]
        last = i
        nm, tag = f['name'], 1 if f['number'] < 16 else 2
        out.append('    // %s %s%s %s = %d;' % (f['label'], '.' if f['kind'] == 'message' else '', f['type'], nm, f['number']))
        out.append('    if (has_%s()) {' % nm)
        if f['kind'] in FIXED:
            out.append('      total_size += %d + %d;' % (tag, FIXED[f['kind']]))
        elif f['kind'] == 'message':
            out += ['      total_size += %d +' % tag,
                    '        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(',
                    '          this->%s(%s));' % (nm, 'default_instance' if hoist in ('group', 'top') else '')]
        else:
            out += ['      total_size += %d +' % tag,
                    '        ::google::protobuf::internal::WireFormatLite::%s(' % SIZEFN[f['kind']],
                    '          this->%s());' % nm]
        out += ['    }', '']
    if last >= 0:
        out.append('  }')
    for f in repeated:
        nm, tag = f['name'], 1 if f['number'] < 16 else 2
        if f['kind'] == 'message':
            out += ['  // repeated .%s %s = %d;' % (f['type'], nm, f['number']),
                    '  total_size += %d * this->%s_size();' % (tag, nm),
                    '  for (int i = 0; i < this->%s_size(); i++) {' % nm,
                    '    total_size +=',
                    '      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(',
                    '        this->%s(i));' % nm,
                    '  }', '']
            continue
        out += ['  // repeated %s %s = %d;' % (f['type'], nm, f['number']),
                '  total_size += %d * this->%s_size();' % (tag, nm),
                '  for (int i = 0; i < this->%s_size(); i++) {' % nm,
                '    total_size += ::google::protobuf::internal::WireFormatLite::%s(' % SIZEFN[f['kind']],
                '      this->%s(i));' % nm,
                '  }', '']
    out += ['  if (!unknown_fields().empty()) {',
            '    total_size +=',
            '      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(',
            '        unknown_fields());',
            '  }',
            '  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();',
            '  _cached_size_ = total_size;',
            '  GOOGLE_SAFE_CONCURRENT_WRITES_END();',
            '  return total_size;',
            '}', '']
    return head + block + '\n'.join(out)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) != 1:
        sys.exit(__doc__)
    va = int(args[0], 16)
    text = draft(va)
    w = os.path.join(ROOT, 'work', '%X' % va)
    os.makedirs(w, exist_ok=True)
    open(os.path.join(w, 'pbsize_draft.cpp'), 'w').write(text)
    print('wrote work/%X/pbsize_draft.cpp' % va)
    if '--try' in sys.argv:
        open(os.path.join(w, 'candidate.cpp'), 'w').write(text)
        r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'match.py'), va_key(va), '--scratch'],
                           capture_output=True, text=True)
        print('\n'.join(l for l in r.stdout.splitlines() if 'bodies not compared' not in l)[:1500])


if __name__ == '__main__':
    main()
