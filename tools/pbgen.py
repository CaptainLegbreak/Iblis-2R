"""Draft a protobuf 2.6 generated message's MergePartialFromCodedStream from the original's code.

  python tools/pbgen.py <VA>        writes work/<VA>/pbgen_draft.cpp (run brief.py <VA> first)

protoc 2.6.1 writes every parser the same way (a for(;;) over ReadTagWithCutoff(127), one case per field number in
order, ExpectTag chaining to the next field, ExpectAtEnd after the last, handle_unusual skipping into the unknown
fields), so the source follows from the fields alone: their tags, the reader each one calls, where each is stored
and its has-bit. This reads those from the disassembly in BRIEF.md, takes the class from its verified vdtor unit
(the one whose MergePartialFromCodedStream carries this address), and writes the generated code. Field kinds it
does not know yet are reported, not guessed: extend KINDS when you meet a new one.

It writes a draft and nothing else; read it, copy it to candidate.cpp, match and submit it as usual.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

PRIM = 'sub_0000000140711F50'   # WireFormatLite::ReadPrimitive<uint32, TYPE_UINT32>, out of line
# kind -> (C++ member type, the call that reads it into &field_, the comment's protobuf type)
KINDS = {
    0x140711F50: ('::google::protobuf::uint32', PRIM + '(input, &%s)', 'uint32'),
    # ReadPrimitive<uint32, TYPE_FIXED32> (or float: the code is the same), ReadLittleEndian32 and its fallback inlined
    0x140753F60: ('::google::protobuf::uint32', 'sub_0000000140753F60(input, &%s)', 'fixed32'),
}
DECLS = {
    0x140711F50: 'bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, '
                 '::google::protobuf::uint32* value);   // 0x0000000140711F50',
    0x140753F60: 'bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, '
                 '::google::protobuf::uint32* value);   // 0x0000000140753F60\n'
                 '// iblis: differs Stream_140753F60 is protobuf\'s io::CodedInputStream (vtable-less: +0 is its input_)',
}

LINE = re.compile(r'^([0-9A-F]{16})\s+(\S+)\s*(.*?)\s*(;.*)?$')


def disasm(va):
    p = os.path.join(ROOT, 'work', '%X' % va, 'BRIEF.md')
    if not os.path.exists(p):
        die('run python tools/brief.py 0x%016X first' % va)
    text = open(p).read()
    body = text.split('## Disassembly', 1)[1].split('```', 2)[1]
    out = []
    for line in body.splitlines():
        m = LINE.match(line.strip())
        if m:
            out.append((int(m.group(1), 16), m.group(2), m.group(3).strip()))
    return out


def owner_class(va):
    """The verified unit that declares this address as a class's MergePartialFromCodedStream: (path, class text)."""
    mark = '// 0x%016X' % va
    for q in ('matched', 'submitted'):
        base = os.path.join(ROOT, 'queue', q)
        for d in sorted(os.listdir(base)):
            p = os.path.join(base, d, 'candidate.cpp')
            if not os.path.exists(p):
                continue
            src = open(p).read()
            for line in src.splitlines():
                if 'MergePartialFromCodedStream' in line and line.rstrip().upper().endswith(mark.upper()):
                    return p, src
    return None, None


def fields(ins):
    """[(tag, offset, has_word, has_bit, kind)] in the order the code reads them."""
    out, tag = [], None
    for i, (a, mn, ops) in enumerate(ins):
        m = re.match(r'cmp (?:edx|byte ptr \[rax\]), (0x[0-9a-f]+|\d+)$', mn + ' ' + ops) if mn == 'cmp' else None
        if m:
            tag = int(m.group(1), 0)
        if mn == 'call':
            tgt = int(ops, 16)
            if tgt in KINDS:
                lea = [o for (_, n, o) in ins[max(0, i - 3):i] if n == 'lea' and o.startswith('rdx, [rdi + ')]
                if not lea:
                    raise ValueError('reader at 0x%X: no lea rdx, [rdi + off] before it' % a)
                off = int(lea[-1].split('+')[1].rstrip(']').strip(), 0)
                setbit = [o for (_, n, o) in ins[i + 1:i + 5] if n == 'or' and o.startswith('dword ptr [rdi + ')]
                if not setbit:
                    raise ValueError('reader at 0x%X: no has-bit set after it' % a)
                w = int(setbit[0].split('+')[1].split(']')[0].strip(), 0)
                bit = int(setbit[0].split(',')[1].strip(), 0)
                out.append((tag, off, w, bit, tgt))
            elif tgt not in (0x140A6B080, 0x140A6C870):
                raise ValueError('call at 0x%X to 0x%X: a field kind pbgen does not know yet' % (a, tgt))
    return out


def generate(va):
    ins = disasm(va)
    path, src = owner_class(va)
    if not src:
        die('no verified unit declares 0x%016X as a MergePartialFromCodedStream' % va)
    cls = re.search(r'class (\w+) : public ::google::protobuf::Message', src).group(1)
    fs = fields(ins)
    if not fs:
        die('no fields found')
    byn = sorted({f[0] >> 3: f for f in fs}.values(), key=lambda f: f[0] >> 3)
    if len(byn) != len(fs):
        die('a field number read twice: repeated fields are not handled yet')
    words = sorted({f[2] for f in fs})
    if words[0] != 0x10:
        die('has-bits are not at +0x10')
    nbits = (len(words))
    # members in offset order; the has-bit index gives the field's place in the .proto
    members = []
    cur = 0x18 + 4 * (nbits - 1) + 4 if nbits > 1 else 0x18
    for f in sorted(fs, key=lambda f: f[1]):
        members.append(f)
    names = {f: 'field%d' % (f[0] >> 3) for f in fs}
    # the class: the verified unit's, with MergePartialFromCodedStream unmarked (it is defined here) and the members
    body = src.split('\n// the constructor', 1)[0]
    body = re.sub(r'(bool MergePartialFromCodedStream\([^)]*\));\s*//\s*0x[0-9A-Fa-f]+', r'\1;', body)
    priv = []
    for f in fs:
        priv.append('    inline void set_has_%s() { _has_bits_[%d] |= 0x%08xu; }' % (names[f], (f[2] - 0x10) // 4, f[3]))
    priv.append('')
    priv.append('    ::google::protobuf::UnknownFieldSet _unknown_fields_;')
    priv.append('    ::google::protobuf::uint32 _has_bits_[%d];' % nbits)
    priv.append('    mutable int _cached_size_;')
    off = 0x10 + 4 * nbits + 4
    for f in members:
        if f[1] != off:
            raise SystemExit('field at +0x%X after +0x%X: a gap pbgen does not lay out yet' % (f[1], off))
        priv.append('    %s %s_;' % (KINDS[f[4]][0], names[f]))
        off += 4
    body = body.replace('    ::google::protobuf::UnknownFieldSet _unknown_fields_;\n', '\n'.join(priv) + '\n')
    body = body.replace('public:\n    ' + cls + '();',
                        'public:\n    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() '
                        '{ return &_unknown_fields_; }\n\n    ' + cls + '();', 1)
    head = [l for l in body.splitlines() if l.startswith('#include')]
    rest = '\n'.join(l for l in body.splitlines() if not l.startswith('#include') and not l.startswith('// A protobuf')
                     and not l.startswith('// destructor from'))
    incs = ['#include "google/protobuf/io/coded_stream.h"'] + head + [
        '#include "google/protobuf/wire_format_lite.h"', '#include "google/protobuf/wire_format.h"']
    decls = sorted({DECLS[f[4]] for f in fs})
    out = ['// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by',
           '// tools/pbgen.py from the fields the original reads).']
    out += list(dict.fromkeys(incs)) + [''] + decls + [''] + [rest.strip(), '']
    out.append('// 0x%016X' % va)
    out.append('bool %s::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)' % cls)
    out.append('{')
    out.append('#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure')
    out.append('  ::google::protobuf::uint32 tag;')
    out.append('  for (;;) {')
    out.append('    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);')
    out.append('    tag = p.first;')
    out.append('    if (!p.second) goto handle_unusual;')
    out.append('    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {')
    for i, f in enumerate(byn):
        n, nm = f[0] >> 3, names[f]
        out.append('      // optional %s %s = %d;' % (KINDS[f[4]][2], nm, n))
        out.append('      case %d: {' % n)
        out.append('        if (tag == %d) {' % f[0])
        if i > 0:
            out.append('         parse_%s:' % nm)
        out.append('          DO_((%s));' % (KINDS[f[4]][1] % ('%s_' % nm)))
        out.append('          set_has_%s();' % nm)
        out.append('        } else {')
        out.append('          goto handle_unusual;')
        out.append('        }')
        if i + 1 < len(byn):
            out.append('        if (input->ExpectTag(%d)) goto parse_%s;' % (byn[i + 1][0], names[byn[i + 1]]))
        else:
            out.append('        if (input->ExpectAtEnd()) goto success;')
        out.append('        break;')
        out.append('      }')
        out.append('')
    out += ['      default: {',
            '      handle_unusual:',
            '        if (tag == 0 ||',
            '            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==',
            '            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {',
            '          goto success;',
            '        }',
            '        DO_(::google::protobuf::internal::WireFormat::SkipField(',
            '              input, tag, mutable_unknown_fields()));',
            '        break;',
            '      }',
            '    }',
            '  }',
            'success:',
            '  return true;',
            'failure:',
            '  return false;',
            '#undef DO_',
            '}', '']
    dst = os.path.join(ROOT, 'work', '%X' % va, 'pbgen_draft.cpp')
    open(dst, 'w').write('\n'.join(out))
    print('wrote %s (%s, %d field(s), class from %s)' % (os.path.relpath(dst, ROOT), cls, len(fs),
                                                         os.path.relpath(path, ROOT)))


if __name__ == '__main__':
    if len(sys.argv) != 2:
        die(__doc__)
    try:
        generate(int(sys.argv[1], 16))
    except ValueError as e:
        die(str(e))
