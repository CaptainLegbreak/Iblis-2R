"""Drafts a protobuf message's ByteSize as protoc 2.6.1 generates it, from the message's verified parser.

    python tools/pbsize.py <VA> [--try]

<VA> is a ByteSize: slot 8 of a generated message's vtable. Its parser (slot 7) must be verified; its unit gives the
class (fields, members, has-bits) and the field comments pbgen.py wrote (label, type, name, number). The draft goes
to work/<VA>/pbsize_draft.cpp; --try also copies it to candidate.cpp and compares it in scratch.

ByteSize visits the singular fields in has-bit order, in groups of eight (one test of the has-bit word per group),
then the repeated ones, then the unknown fields (WireFormat::ComputeUnknownFieldsSize, whose out-of-line copy
google/protobuf/wire_format_ltcg.h defines so the compiler knows the registers it keeps), and stores the total in
_cached_size_. Covered: singular scalars, enums, strings and bytes, and repeated strings. A field whose has-bit the
parser's unit does not show (a message field, read through an out-of-line mutable accessor) stops the draft.
"""
import os, re, struct, subprocess, sys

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
                if slots[11] == 0x140711E80 or all(BASE <= s < BASE + 0x10000000 for s in slots):
                    return slots
            i = data.find(needle, i + 1)
    raise ValueError('0x%X is not slot %d of a message vtable' % (va, SLOT_BYTESIZE))


def verified_unit(va):
    for q in ('matched', 'submitted'):
        p = os.path.join(ROOT, 'queue', q, '%X' % va, 'candidate.cpp')
        if os.path.exists(p):
            return p
    return None


def draft(va):
    slots = vtable(va)
    parser = slots[7]
    path = verified_unit(parser)
    if not path:
        raise ValueError('the parser 0x%X is not verified' % parser)
    src = open(path).read()
    m = CLASS.search(src)
    if not m:
        raise ValueError('no generated message class in %s' % path)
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
    for f in singular:
        if f['name'] not in bits:
            raise ValueError('field %s has no has-bit in the parser unit (a message field?)' % f['name'])
        if f['kind'] not in SIZEFN and f['kind'] not in FIXED:
            raise ValueError('field %s: type %s not covered' % (f['name'], f['type']))
        f['index'] = bits[f['name']]
    for f in repeated:
        if f['kind'] not in ('string', 'bytes'):
            raise ValueError('repeated field %s: type %s not covered' % (f['name'], f['type']))
        if not re.search(r'inline int %s_size\(\) const' % f['name'], block):
            raise ValueError('repeated field %s has no %s_size() in the class' % (f['name'], f['name']))
    singular.sort(key=lambda f: f['index'])
    repeated.sort(key=lambda f: f['number'])

    # the class: ByteSize, the parser's address, and the accessors ByteSize reads
    adds = ['    int ByteSize() const;']
    getters = []
    for f in singular:
        nm, word, bit = f['name'], f['index'] // 32, f['index'] % 32
        getters.append('    inline bool has_%s() const { return (_has_bits_[%d] & 0x%08xu) != 0; }' % (nm, word, 1 << bit))
        if f['kind'] in ('string', 'bytes'):
            if not re.search(r'const ::google::protobuf::string& %s\(\) const' % nm, block):
                getters.append('    inline const ::google::protobuf::string& %s() const { return *%s_; }' % (nm, nm))
        elif f['kind'] == 'enum':
            et = f['type'].split()[1]
            getters.append('    inline %s %s() const { return %s_; }' % (et, nm, nm))
        elif f['kind'] in CTYPE:
            if f['kind'] not in FIXED:
                getters.append('    inline %s %s() const { return %s_; }' % (CTYPE[f['kind']], nm, nm))
    getters.append('    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }')
    block = re.sub(r'(    bool MergePartialFromCodedStream\(::google::protobuf::io::CodedInputStream\* input\);)[^\n]*',
                   lambda mm: '%s   // 0x%016X\n%s' % (mm.group(1), parser, '\n'.join(adds)), block, count=1)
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
    last = -1
    for f in singular:
        i = f['index']
        if last < 0 or i // 8 != last // 8:
            if last >= 0:
                out.append('  }')
            out.append('  if (_has_bits_[%d / 32] & (0xffu << (%d %% 32))) {' % (i, i))
        last = i
        nm, tag = f['name'], 1 if f['number'] < 16 else 2
        out.append('    // %s %s %s = %d;' % (f['label'], f['type'], nm, f['number']))
        out.append('    if (has_%s()) {' % nm)
        if f['kind'] in FIXED:
            out.append('      total_size += %d + %d;' % (tag, FIXED[f['kind']]))
        else:
            out += ['      total_size += %d +' % tag,
                    '        ::google::protobuf::internal::WireFormatLite::%s(' % SIZEFN[f['kind']],
                    '          this->%s());' % nm]
        out += ['    }', '']
    if last >= 0:
        out.append('  }')
    for f in repeated:
        nm, tag = f['name'], 1 if f['number'] < 16 else 2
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
