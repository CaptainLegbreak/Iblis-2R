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
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import consistency

PRIM = 'sub_00000001406A2250'   # WireFormatLite::ReadPrimitive<uint32, TYPE_UINT32>, out of line
# kind -> (C++ member type, the call that reads it into &field_, the comment's protobuf type)
KINDS = {
    0x1406A2250: ('::google::protobuf::uint32', PRIM + '(input, &%s)', 'uint32'),
    # ReadPrimitive<uint32, TYPE_FIXED32> (or float: the code is the same), ReadLittleEndian32 and its fallback inlined
    0x1406E4260: ('::google::protobuf::uint32', 'sub_00000001406E4260(input, &%s)', 'fixed32'),
    # ReadPrimitive<int32, TYPE_INT32>, out of line (0x1406AFF60)
    0x1406AFF60: ('::google::protobuf::int32', 'sub_00000001406AFF60(input, &%s)', 'int32'),
    # ReadPrimitive<double, TYPE_DOUBLE>, out of line in the library
    0x1409F26E0: ('double', 'sub_00000001409F26E0(input, &%s)', 'double', 8),
    # inlined from wire_format_lite_inl.h
    'uint64': ('::google::protobuf::uint64',
               '::google::protobuf::internal::WireFormatLite::ReadPrimitive<\n'
               '                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(\n'
               '                 input, &%s)', 'uint64', 8),
    'int64': ('::google::protobuf::int64',
              '::google::protobuf::internal::WireFormatLite::ReadPrimitive<\n'
              '                   ::google::protobuf::int64, ::google::protobuf::internal::WireFormatLite::TYPE_INT64>(\n'
              '                 input, &%s)', 'int64', 8),
    'bool': ('bool',
             '::google::protobuf::internal::WireFormatLite::ReadPrimitive<\n'
             '                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(\n'
             '                 input, &%s)', 'bool', 1),
}
DECLS = {
    0x1406A2250: 'bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, '
                 '::google::protobuf::uint32* value);   // 0x00000001406A2250',
    0x1406E4260: 'bool sub_00000001406E4260(::google::protobuf::io::CodedInputStream* input, '
                 '::google::protobuf::uint32* value);   // 0x00000001406E4260',
    'uint64': None,
    0x1406AFF60: 'bool sub_00000001406AFF60(::google::protobuf::io::CodedInputStream* input, '
                 '::google::protobuf::int32* value);   // 0x00000001406AFF60',
    0x1409F26E0: 'bool sub_00000001409F26E0(::google::protobuf::io::CodedInputStream* input, double* value);'
                 '   // 0x00000001409F26E0',
    'bool': None,
    'int64': None,
}

_IMG = None


def code(va):
    """[(address, mnemonic, operands)] of the function at va, from the image (capstone)."""
    global _IMG
    import capstone
    if _IMG is None:
        _IMG = Image(settings()['image'])
    size = functions().get(va_key(va), {}).get('size')
    if not size:
        raise ValueError('0x%X is not a function start' % va)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    return [(i.address, i.mnemonic, i.op_str) for i in md.disasm(_IMG.read(va - BASE, size), va)]


def disasm(va):
    return code(va)


def registry_decl(va):
    """(name, declaration text) of a callee as the verified tree declares it."""
    e = consistency.registry()['functions'].get(va_key(va))
    if not e or not e.get('text'):
        raise ValueError('0x%X has no verified declaration yet' % va)
    return e['name'], e['text'].rstrip(';').strip()


def accessor(va):
    """A generated mutable_x(): (has word, has bit, field offset), from its code."""
    ins = code(va)
    word = bit = off = None
    for a, mn, ops in ins[:8]:
        m = re.match(r'dword ptr \[rcx \+ (0x[0-9a-f]+)\], (0x[0-9a-f]+|\d+)$', ops)
        if mn == 'or' and m and word is None:
            word, bit = int(m.group(1), 0), int(m.group(2), 0)
        m = re.match(r'r\w+, qword ptr \[rcx \+ (0x[0-9a-f]+)\]$', ops)
        if mn == 'mov' and m and off is None:
            off = int(m.group(1), 0)
        m = re.match(r'qword ptr \[rcx \+ (0x[0-9a-f]+)\], 0$', ops)
        if mn == 'cmp' and m and off is None:
            off = int(m.group(1), 0)
    if None in (word, bit, off):
        raise ValueError('0x%X does not read as a mutable accessor (has-bit, then the field)' % va)
    return word, bit, off


DUMP_BASE = 0x7FF62C4C0000    # the image's pointers in .rdata carry the dump's base (tools/vdtor_port.py)
SLOT_MERGE = 7                # MessageLite's slot for MergePartialFromCodedStream (message_lite.h)


def vtable_owner(va):
    """The deleting destructor in slot 0 of the vtable whose slot 7 is va, or None."""
    code(va)
    needle = struct.pack('<Q', va + DUMP_BASE)
    for name, sva, vs, rp, rs in _IMG.secs:
        if name != '.rdata':
            continue
        data = _IMG.d[rp:rp + rs]
        i = data.find(needle)
        while i >= 0:
            if i % 8 == 0 and i >= 8 * SLOT_MERGE:
                q = struct.unpack_from('<Q', data, i - 8 * SLOT_MERGE)[0] - DUMP_BASE
                if BASE <= q < BASE + 0x10000000:
                    return q
            i = data.find(needle, i + 1)
    return None


def bare_class(va):
    """A class for a message whose vdtor unit is not verified yet: named after its deleting destructor, with
    MergePartialFromCodedStream only (nothing here makes its vtable)."""
    d = vtable_owner(va)
    if d is None:
        return None, None
    cls = 'Object_%X' % d
    src = '\n'.join([
        '#include "google/protobuf/message.h"',
        '#include "google/protobuf/unknown_field_set.h"',
        '',
        '// the message whose vtable at slot 0 has 0x%016X (its deleting destructor)' % d,
        'class %s : public ::google::protobuf::Message' % cls,
        '{',
        'public:',
        '    %s();' % cls,
        '',
        '    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x%016X' % va,
        '',
        'private:',
        '    ::google::protobuf::UnknownFieldSet _unknown_fields_;',
        '};',
        ''])
    return 'vtable (0x%016X)' % d, src


_OWNERS = None
_MERGE = re.compile(r'MergePartialFromCodedStream\([^)]*\)\s*;\s*//\s*(0x[0-9A-Fa-f]{16})\s*$', re.M)


def owner_class(va):
    """The verified unit that declares this address as a class's MergePartialFromCodedStream: (path, its text)."""
    global _OWNERS
    if _OWNERS is None:
        _OWNERS = {}
        for q in ('matched', 'submitted'):
            base = os.path.join(ROOT, 'queue', q)
            for d in sorted(os.listdir(base)):
                p = os.path.join(base, d, 'candidate.cpp')
                if not os.path.exists(p):
                    continue
                src = open(p, errors='replace').read()
                if 'MergePartialFromCodedStream' not in src or 'thunk vdtor' not in src:
                    continue
                for m in _MERGE.finditer(src):
                    _OWNERS.setdefault(int(m.group(1), 16), p)
    p = _OWNERS.get(va)
    return (p, open(p).read()) if p else (None, None)


def bitval(ins, k, text):
    """The has-bit an 'or dword ptr [this + w], x' sets: x itself, or the constant a register was last tested
    against or loaded with (or [rdi + 0x10], ecx after cmp ecx, 1)."""
    x = text.split(',')[1].strip()
    if re.match(r'(0x[0-9a-f]+|\d+)$', x):
        return int(x, 0)
    for (_, n, o) in reversed(ins[max(0, k - 40):k]):
        m = re.match(r'%s, (0x[0-9a-f]+|\d+)$' % x, o)
        if n in ('cmp', 'mov') and m:
            return int(m.group(1), 0)
    raise ValueError('has-bit in %s: no constant for %s' % (text, x))


def enum_field(ins, i, j, T, tag):
    """An inlined enum read: the field number AddVarint gets, the valid values the inlined switch tests, the store."""
    num = next((int(o.split(',')[1], 0) for (_, n, o) in reversed(ins[j - 4:j]) if n == 'mov' and o.startswith('edx, ')), None)
    after = ins[j + 1:j + 8]
    # a switch through a jump table puts the valid case (has-bit, store) before AddVarint
    tbl = [(k, o) for k, (_, n, o) in enumerate(ins[i:j], i) if n == 'mov'
           and re.match(r'ecx, dword ptr \[r\w+ \+ rax\*4 \+ (0x[0-9a-f]+)\]$', o)]
    if tbl:
        after = ins[tbl[-1][0] + 1:j]
    setbit = [o for (_, n, o) in after if n == 'or' and o.startswith('dword ptr [%s + ' % T)]
    store = [o for (_, n, o) in after if n == 'mov' and re.match(r'dword ptr \[%s \+ 0x[0-9a-f]+\], (e\w+|r\d+d)$' % T, o)]
    if num is None or not setbit or not store:
        raise ValueError('enum read at 0x%X: no field number, has-bit or store' % ins[i][0])
    # the chain of tests between the read and AddVarint
    k = max(k for k in range(i, j) if ins[k][1] in ('call', 'jmp', 'mov') and ins[k][2].startswith(('qword ptr [', '0x'))
            and k < j - 1) if False else None
    valid, acc, seen = set(), 0, False
    span = ins[i:j]
    start = max(idx for idx, (_, n, o) in enumerate(span) if n == 'mov' and o.startswith('qword ptr [') and o.endswith(', rax')) \
        if any(n == 'mov' and o.startswith('qword ptr [') and o.endswith(', rax') for (_, n, o) in span) else 0
    chain = span[start + 1:]
    for idx, (_, n, o) in enumerate(chain):
        nxt = chain[idx + 1][1] if idx + 1 < len(chain) else ''
        if n == 'test' and nxt == 'je':
            valid.add(acc); seen = True
        elif n == 'sub' and o.startswith('ecx, ') and nxt == 'je':
            acc += int(o.split(',')[1], 0); valid.add(acc); seen = True
        elif n == 'cmp' and re.match(r'e\w\w, ', o) and nxt in ('je', 'jne'):
            valid.add(acc + int(o.split(',')[1], 0)); seen = True
        elif n == 'cmp' and re.match(r'e\w\w, ', o) and nxt in ('ja', 'jbe'):
            valid.update(range(0, int(o.split(',')[1], 0) + 1)); seen = True
    if tbl:
        k, o = tbl[-1]
        cmpk = next(((int(oo.split(',')[1], 0)) for (_, nn, oo) in reversed(ins[k - 5:k]) if nn == 'cmp'), None)
        disp = int(re.search(r'\+ (0x[0-9a-f]+)\]$', o).group(1), 0)
        setat = next(aa for (aa, nn, oo) in after if nn == 'or')
        raw = _IMG.read(disp, 4 * (cmpk + 1))
        valid = {v for v in range(cmpk + 1) if BASE + struct.unpack_from('<I', raw, 4 * v)[0] == setat}
        seen = True
    if not seen or not valid:
        raise ValueError('enum read at 0x%X: its valid values are not a test chain pbgen reads' % ins[i][0])
    off = int(store[0].split('+')[1].split(']')[0].strip(), 0)
    w = int(setbit[0].split('+')[1].split(']')[0].strip(), 0)
    bit = int(setbit[0].split(',')[1].strip(), 0)
    if tag is None or tag >> 3 != num:
        tag = (num << 3) | 0
    return dict(tag=tag, off=off, word=w, bit=bit, kind='enum', valid=sorted(valid), reader=None)


def fields(ins):
    """[dict(tag, off, word, bit, kind, ...)] in the order the code reads them."""
    out, tag, consumed = [], None, set()
    # the registers the prologue keeps this (rcx) and the stream (rdx) in
    T = next((o.split(',')[0] for (_, n, o) in ins[:24] if n == 'mov' and o.endswith(', rcx')), 'rdi')
    I = next((o.split(',')[0] for (_, n, o) in ins[:24] if n == 'mov' and o.endswith(', rdx')), 'rbx')
    for i, (a, mn, ops) in enumerate(ins):
        m = re.match(r'(?:edx|byte ptr \[rax\]), (0x[0-9a-f]+|\d+)$', ops) if mn == 'cmp' else None
        if m:
            tag = int(m.group(1), 0)
        # ExpectTag of a two-byte tag tests its second byte next
        m = re.match(r'byte ptr \[rax \+ 1\], (0x[0-9a-f]+|\d+)$', ops) if mn == 'cmp' else None
        if m and tag is not None:
            tag = (tag & 0x7F) | (int(m.group(1), 0) << 7)
        if mn != 'call' or not re.match(r'0x[0-9a-f]+$', ops):
            continue
        tgt = int(ops, 16)
        if tgt in (0x1409F1370, 0x1409F2B60):
            continue
        if any(f.get('reader') == tgt and f.get('at') == a for f in out):
            continue
        if tgt in REPREADERS:
            packed = REPREADERS[tgt][0]
            reg = 'rdx' if packed else 'r9'
            lea = [o for (_, n, o) in ins[max(0, i - 5):i] if n == 'lea' and o.startswith('%s, [%s + ' % (reg, T))]
            if not lea:
                raise ValueError('repeated reader at 0x%X: no lea %s, [this + off]' % (a, reg))
            off = int(lea[-1].split('+')[1].rstrip(']').strip(), 0)
            f = next((x for x in out if x.get('kind') == 'reprim' and x['off'] == off), None)
            if f is None:
                f = dict(off=off, word=None, bit=None, kind='reprim', reader=None, tag=None)
                out.append(f)
            f['packed_reader' if packed else 'rep_reader'] = tgt
            f['packed_tag' if packed else 'rep_tag'] = tag
            continue
        if tgt in KINDS:
            lea = [o for (_, n, o) in ins[max(0, i - 3):i] if n == 'lea' and o.startswith('rdx, [%s + ' % T)]
            if not lea:
                raise ValueError('reader at 0x%X: no lea rdx, [rdi + off] before it' % a)
            off = int(lea[-1].split('+')[1].rstrip(']').strip(), 0)
            setbit = [o for (_, n, o) in ins[i + 1:i + 5] if n == 'or' and o.startswith('dword ptr [%s + ' % T)]
            if not setbit:
                raise ValueError('reader at 0x%X: no has-bit set after it' % a)
            w = int(setbit[0].split('+')[1].split(']')[0].strip(), 0)
            bit = int(setbit[0].split(',')[1].strip(), 0)
            out.append(dict(tag=tag, off=off, word=w, bit=bit, kind='scalar', reader=tgt))
            continue
        # an enum: ReadPrimitive<int, TYPE_ENUM> inlined (ReadVarint32 and its fallback), Enum_IsValid inlined, then
        # set_x() or mutable_unknown_fields()->AddVarint(number, value) (0x140A03340)
        if tgt in (0x1409F12E0, 0x1409F1520) and a in consumed:
            continue
        if tgt in (0x1409F12E0, 0x1409F1520):
            j = next((k for k in range(i + 1, min(len(ins), i + 60))
                      if ins[k][1] == 'call' and ins[k][2] == '0x140a03340'), None)
            if j is not None:
                f = enum_field(ins, i, j, T, tag)
                for (aa, nn, oo) in ins[i:j]:
                    if nn == 'call':
                        consumed.add(aa)
                consumed.add(ins[j][0])
                out.append(f)
                continue
        if tgt == 0x140A03340 and a in consumed:
            continue
        # an inlined varint: ReadPrimitive<uint64> (ReadVarint64: one byte stored here, else ReadVarint64Fallback)
        if tgt == 0x1409F1520 and i and ins[i - 1][1:] == ('mov', 'rcx, ' + I):
            back = ins[max(0, i - 12):i]
            lea = [o for (_, n, o) in back if n == 'lea' and o.startswith('rdx, [%s + ' % T)]
            store = [o for (_, n, o) in back if n == 'mov' and o.startswith(('qword ptr [rdx], ', 'dword ptr [rdx], '))]
            setbit = [o for (_, n, o) in ins[i + 1:i + 10] if n == 'or' and o.startswith('dword ptr [%s + ' % T)]
            after = ins[i + 1:i + 10]
            bstore = [o for (_, n, o) in after if n == 'mov' and re.match(r'byte ptr \[' + T + r' \+ 0x[0-9a-f]+\], al$', o)]
            tmp = [o for (_, n, o) in back if n == 'lea' and o.startswith('rdx, [rsp + ')]
            qstore = [o for (_, n, o) in after[:6] if n == 'mov' and re.match(r'qword ptr \[' + T + r' \+ 0x[0-9a-f]+\], r\w+$', o)]
            if tmp and qstore and setbit and not any(n in ('shr', 'neg', 'xor', 'setne', 'sar') for (_, n, o) in after[:6]):
                # ReadPrimitive<int64, TYPE_INT64>: ReadVarint64 into a temp, then the field
                off = int(qstore[0].split('+')[1].split(']')[0].strip(), 0)
                w = int(setbit[0].split('+')[1].split(']')[0].strip(), 0)
                bit = int(setbit[0].split(',')[1].strip(), 0)
                out.append(dict(tag=tag, off=off, word=w, bit=bit, kind='scalar', reader='int64'))
                continue
            if tmp and bstore and setbit and any(n == 'setne' for (_, n, o) in after):
                off = int(bstore[0].split('+')[1].split(']')[0].strip(), 0)
                w = int(setbit[0].split('+')[1].split(']')[0].strip(), 0)
                bit = int(setbit[0].split(',')[1].strip(), 0)
                out.append(dict(tag=tag, off=off, word=w, bit=bit, kind='scalar', reader='bool'))
                continue
            if lea and store and setbit and store[-1].startswith('qword'):
                off = int(lea[-1].split('+')[1].rstrip(']').strip(), 0)
                w = int(setbit[0].split('+')[1].split(']')[0].strip(), 0)
                bit = int(setbit[0].split(',')[1].strip(), 0)
                out.append(dict(tag=tag, off=off, word=w, bit=bit, kind='scalar', reader='uint64'))
                continue
        # a string field: mutable_x() inlined (has-bit, a new string for the empty one), WireFormatLite::ReadString
        # (0x140A02E70), then the UTF-8 check (0x140A19E20) Blizzard's build fails the parse on
        if tgt in (0x140A02E70, 0x140A02F20) and i and ins[i - 1][1:] == ('mov', 'rcx, ' + I):
            back = ins[max(0, i - 30):i]
            setbit = [o for (_, n, o) in back if n == 'or' and o.startswith('dword ptr [%s + ' % T)]
            load = [o for (_, n, o) in back if n == 'mov' and re.match(r'rdx, qword ptr \[' + T + r' \+ 0x[0-9a-f]+\]$', o)]
            verify = any(n == 'call' and o == '0x140a19e20' for (_, n, o) in ins[i + 1:i + 8])
            if setbit and load:
                off = int(load[-1].split('+')[1].rstrip(']').strip(), 0)
                w = int(setbit[-1].split('+')[1].split(']')[0].strip(), 0)
                bit = bitval(ins, i, setbit[-1])
                out.append(dict(tag=tag, off=off, word=w, bit=bit, kind='string', verify=verify, reader=tgt, at=a))
                continue
        if tgt == 0x140A19E20:
            continue
        # a message field: mutable_x() on this, then ReadMessageNoVirtual(input, that)
        nxt = ins[i + 1:i + 4]
        prev = ins[i - 1] if i else None
        if prev and prev[1:] == ('mov', 'rcx, ' + T) and [n[1:] for n in nxt[:2]] == [('mov', 'rdx, rax'), ('mov', 'rcx, ' + I)] \
                and nxt[2][1] == 'call':
            rd = int(nxt[2][2], 16)
            w, bit, off = accessor(tgt)
            out.append(dict(tag=tag, off=off, word=w, bit=bit, kind='message', mutable=tgt, reader=rd, at=nxt[2][0]))
            continue
        # a repeated message field: foo_.Add() (RepeatedPtrField<T>::Add, out of line) on the field, then
        # ReadMessageNoVirtual(input, that)
        m = re.match(r'rcx, \[%s \+ (0x[0-9a-f]+)\]$' % T, prev[2]) if prev and prev[1] == 'lea' else None
        if m and [n[1:] for n in nxt[:2]] == [('mov', 'rdx, rax'), ('mov', 'rcx, ' + I)] and nxt[2][1] == 'call':
            k = i + 3
            out.append(dict(tag=tag, off=int(m.group(1), 0), word=None, bit=None, kind='repeated', add=tgt,
                            reader=int(nxt[2][2], 16), at=nxt[2][0],
                            verify=any(n == 'call' and o == '0x140a19e20' for (_, n, o) in ins[k + 1:k + 14])))
            continue
        raise ValueError('call at 0x%X to 0x%X: a field kind pbgen does not know yet' % (a, tgt))
    return out


# out-of-line WireFormatLite readers of repeated primitives: address -> (packed?, C++ type, protobuf type, declaration)
_RF = '::google::protobuf::RepeatedField< %s>* values'
_IN = '::google::protobuf::io::CodedInputStream* input'
REPREADERS = {
    0x1406C5FE0: (False, '::google::protobuf::int32', 'int32',
                  'bool sub_00000001406C5FE0(int tag_size, ::google::protobuf::uint32 tag, %s, %s);' % (
                      _IN, _RF.replace('values', 'value') % '::google::protobuf::int32')),
    0x1406C61B0: (False, '::google::protobuf::uint32', 'uint32',
                  'bool sub_00000001406C61B0(int tag_size, ::google::protobuf::uint32 tag, %s, %s);' % (
                      _IN, _RF % '::google::protobuf::uint32')),
    0x1406C6580: (True, '::google::protobuf::uint32', 'uint32',
                  'bool sub_00000001406C6580(%s, %s);' % (_IN, _RF % '::google::protobuf::uint32')),
    0x1406C63B0: (True, '::google::protobuf::int32', 'int32',
                  'bool sub_00000001406C63B0(%s, %s);' % (_IN, _RF % '::google::protobuf::int32')),
    0x14110B050: (True, '::google::protobuf::uint64', 'uint64',
                  'bool sub_000000014110B050(%s, %s);' % (_IN, _RF % '::google::protobuf::uint64')),
    0x14119E4A0: (True, '::google::protobuf::uint32', 'fixed32',
                  'bool sub_000000014119E4A0(%s, %s);' % (_IN, _RF % '::google::protobuf::uint32')),
}

BUILTIN = {'void', 'char', 'int', 'unsigned', 'bool', 'long', 'short'}


def fwd(t):
    """A forward declaration of a type a declaration names; nothing for a built-in one (void*)."""
    return '' if t in BUILTIN else 'class %s;' % t


REPEATED = '''// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_140131720
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};'''


def _ptype(text):
    """The pointee type of a registry declaration's return or last parameter: 'Value_1410642B0* sub_...(...)'."""
    return text


def generate(va):
    ins = disasm(va)
    path, src = owner_class(va)
    if not src:
        path, src = bare_class(va)
    if not src:
        raise ValueError('no verified unit declares 0x%016X as a MergePartialFromCodedStream' % va)
    cls = re.search(r'class (\w+) : public ::google::protobuf::Message', src).group(1)
    fs = fields(ins)
    if not fs:
        raise ValueError('no fields found')
    for f in fs:
        if f['kind'] != 'reprim':
            continue
        rt, pt = f.get('rep_tag'), f.get('packed_tag')
        if rt is None or pt is None or not f.get('rep_reader') or not f.get('packed_reader'):
            raise ValueError('repeated field at +0x%X: one of its two readers is not known yet' % f['off'])
        # protoc tests the declared form first; an unpacked field loops on its own tag (ExpectTag), a packed one never
        # expects its unpacked tag
        exp = [int(o.split(',')[1], 0) for (_, n, o) in ins if n == 'cmp' and o.startswith('byte ptr [rax], ')]
        f['packed'] = rt not in exp
        f['tag'], f['alt_tag'] = (pt, rt) if f['packed'] else (rt, pt)
        prim = REPREADERS[f['rep_reader']]
        f['ptype'], f['etype'] = prim[2], prim[1]
    byn = sorted({f['tag'] >> 3: f for f in fs}.values(), key=lambda f: f['tag'] >> 3)
    if len(byn) != len(fs):
        raise ValueError('a field number read twice: repeated fields are not handled yet')
    words = sorted({f['word'] for f in fs if f['word'] is not None}) or [0x10]
    if words[0] != 0x10:
        raise ValueError('has-bits are not at +0x10')
    nwords = (max(words) - 0x10) // 4 + 1
    for f in fs:
        f['name'] = 'field%d' % (f['tag'] >> 3)
    decls, members, methods, publics = [], [], [], []
    incs_extra = set()
    enums = []
    for f in fs:
        if f['kind'] == 'scalar':
            k = KINDS[f['reader']]
            ctype, call, ptype = k[:3]
            f['ctype'], f['size'], f['ptype'] = ctype, (k[3] if len(k) > 3 else 4), ptype
            f['read'] = call % (f['name'] + '_')
            if DECLS[f['reader']]:
                decls.append(DECLS[f['reader']])
            else:
                incs_extra.add('#include "google/protobuf/wire_format_lite_inl.h"')
            methods.append('    inline void set_has_%s() { _has_bits_[%d] |= 0x%08xu; }'
                           % (f['name'], (f['word'] - 0x10) // 4, f['bit']))
        elif f['kind'] == 'reprim':
            nm = f['name']
            f['ctype'], f['size'], f['align'] = '::google::protobuf::RepeatedField< %s>' % f['etype'], 0x10, 8
            incs_extra.add('#include "google/protobuf/repeated_field.h"')
            decls.append(REPREADERS[f['rep_reader']][3] + '   // 0x%016X' % f['rep_reader'])
            decls.append(REPREADERS[f['packed_reader']][3] + '   // 0x%016X' % f['packed_reader'])
            publics.append('    inline ::google::protobuf::RepeatedField< %s>* mutable_%s() { return &%s_; }'
                           % (f['etype'], nm, nm))
            # protoc 2.6.1 passes the field's declared tag here, the packed one for a packed field
            dtag = f['packed_tag'] if f['packed'] else f['rep_tag']
            rep = 'sub_%016X(%d, %d, input, this->mutable_%s())' % (
                f['rep_reader'], 1 if dtag < 128 else 2, dtag, nm)
            pk = 'sub_%016X(input, this->mutable_%s())' % (f['packed_reader'], nm)
            f['read'], f['alt_read'] = (pk, rep) if f['packed'] else (rep, pk)
        elif f['kind'] == 'repeated' and f['reader'] in (0x140A02E70, 0x140A02F20):
            # repeated string or bytes: RepeatedPtrField<string>::Add out of line, ReadString/ReadBytes, and for a
            # string the UTF-8 check on the element just read
            nm = f['name']
            f['ctype'], f['size'], f['align'] = '::google::protobuf::RepeatedPtrField< ::google::protobuf::string>', 0x18, 8
            f['ptype'] = 'string' if f['reader'] == 0x140A02E70 else 'bytes'
            decls.append('struct RepeatedPtrField_140131720;')
            try:
                aname, atext = registry_decl(f['add'])
                atype = re.match(r'\s*(\w+)\s*\*', atext).group(1)
            except ValueError:
                aname, atype = 'sub_%016X' % f['add'], '::google::protobuf::string'
            if atype not in ('::google::protobuf::string', 'String_1400357E0'):
                decls.append(fwd(atype))
            decls.append('%s* %s(RepeatedPtrField_140131720* pField);   // 0x%016X' % (atype, aname, f['add']))
            arg = '%s(reinterpret_cast<RepeatedPtrField_140131720*>(&%s_))' % (aname, nm)
            if atype not in ('::google::protobuf::string', 'String_1400357E0'):
                decls.append('// iblis: differs %s is protobuf\'s string (Blizzard\'s String_1400357E0)' % atype)
                arg = 'reinterpret_cast< ::google::protobuf::string*>(%s)' % arg
            publics += ['    inline ::google::protobuf::string* add_%s() { return %s; }' % (nm, arg),
                        '    inline int %s_size() const { return %s_.size(); }' % (nm, nm),
                        '    inline const ::google::protobuf::string& %s(int index) const { return %s_.Get(index); }' % (nm, nm)]
            incs_extra.add('#include "google/protobuf/generated_message_util.h"')
            incs_extra.add('#include "google/protobuf/repeated_field.h"')
            f['read'] = ('::google::protobuf::internal::WireFormatLite::%s(\n'
                         '                input, this->add_%s())'
                         % ('ReadString' if f['reader'] == 0x140A02E70 else 'ReadBytes', nm))
            if f.get('verify'):
                f['read2'] = ('::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(\n'
                              '            this->%s(this->%s_size() - 1), '
                              '::google::protobuf::internal::WireFormat::PARSE, "%s")' % (nm, nm, nm))
        elif f['kind'] == 'repeated':
            rname, rtext = registry_decl(f['reader'])
            vtype = re.search(r',\s*(?:const\s+)?(\w+)\s*\*\s*\w*\s*\)$', rtext).group(1)
            f['ctype'], f['size'], f['align'], f['ptype'] = 'RepeatedPtrField_140131720', 0x18, 8, vtype
            decls.append(fwd(vtype))
            decls.append(REPEATED)
            rt = re.sub(r'\(\s*\w+\s*\*\s*(\w+)\s*,', r'(::google::protobuf::io::CodedInputStream* \1,', rtext, count=1)
            decls.append('%s;   // 0x%016X' % (rt, f['reader']))
            try:
                aname, atext = registry_decl(f['add'])
                atype = re.match(r'\s*(\w+)\s*\*', atext).group(1)
            except ValueError:
                aname, atype = 'sub_%016X' % f['add'], vtype
            if atype != vtype:
                decls.append(fwd(atype))
            decls.append('%s* %s(RepeatedPtrField_140131720* pField);   // 0x%016X' % (atype, aname, f['add']))
            if atype != vtype:
                decls.append('// iblis: differs %s and %s are one message: Add() makes what the reader reads'
                             % (atype, vtype))
            arg = '%s(&%s_)' % (aname, f['name'])
            if atype != vtype:
                arg = 'reinterpret_cast<%s*>(%s)' % (vtype, arg)
            publics.append('    inline %s* add_%s() { return %s; }' % (vtype, f['name'], arg))
            f['read'] = '%s(input, add_%s())' % (rname, f['name'])
        elif f['kind'] == 'enum':
            nm = f['name']
            et = '%s_%s' % (cls, nm.capitalize())
            f['ctype'], f['size'], f['ptype'], f['etype'] = et, 4, 'enum ' + et, et
            enums.append('enum %s {\n%s\n};' % (et, ',\n'.join('  %s_%d = %d' % (et, v, v) for v in f['valid'])))
            enums.append('inline bool %s_IsValid(int value) {\n  switch(value) {\n%s\n      return true;\n'
                         '    default:\n      return false;\n  }\n}' % (et, '\n'.join('    case %d:' % v for v in f['valid'])))
            publics += ['    inline void set_%s(%s value) {' % (nm, et),
                        '      assert(%s_IsValid(value));' % et,
                        '      set_has_%s();' % nm,
                        '      %s_ = value;' % nm,
                        '    }']
            methods.append('    inline void set_has_%s() { _has_bits_[%d] |= 0x%08xu; }'
                           % (nm, (f['word'] - 0x10) // 4, f['bit']))
            incs_extra.add('#include "google/protobuf/wire_format_lite_inl.h"')
            incs_extra.add('#include "google/protobuf/io/coded_stream_ltcg.h"')
        elif f['kind'] == 'string':
            f['ctype'], f['size'], f['ptype'] = '::google::protobuf::string*', 8, 'string' if f['reader'] == 0x140A02E70 else 'bytes'
            nm = f['name']
            publics += ['    inline const ::google::protobuf::string& %s() const { return *%s_; }' % (nm, nm),
                        '    inline ::google::protobuf::string* mutable_%s() {' % nm,
                        '      set_has_%s();' % nm,
                        '      if (%s_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {' % nm,
                        '        // Blizzard\'s build: a new string from the game\'s allocator, null if that fails',
                        '        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);',
                        '        %s_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;' % nm,
                        '      }',
                        '      return %s_;' % nm,
                        '    }']
            methods.append('    inline void set_has_%s() { _has_bits_[%d] |= 0x%08xu; }'
                           % (nm, (f['word'] - 0x10) // 4, f['bit']))
            incs_extra.add('#include "google/protobuf/generated_message_util.h"')
            f['read'] = ('::google::protobuf::internal::WireFormatLite::%s(\n'
                         '                input, this->mutable_%s())'
                         % ('ReadString' if f['reader'] == 0x140A02E70 else 'ReadBytes', nm))
            if f['verify']:
                f['read2'] = ('::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(\n'
                              '            this->%s(), ::google::protobuf::internal::WireFormat::PARSE, "%s")' % (nm, nm))
        else:
            mname, mtext = registry_decl(f['mutable'])
            rname, rtext = registry_decl(f['reader'])
            # the field's type is the one its reader takes; the accessor, a member here, returns it
            vtype = re.search(r',\s*(?:const\s+)?(\w+)\s*\*\s*\w*\s*\)$', rtext).group(1)
            f['ctype'], f['size'], f['ptype'] = vtype + '*', 8, vtype
            decls.append(fwd(vtype))
            rt = re.sub(r'\(\s*\w+\s*\*\s*(\w+)\s*,', r'(::google::protobuf::io::CodedInputStream* \1,', rtext, count=1)
            decls.append('%s;   // 0x%016X' % (rt, f['reader']))
            # the accessor keeps a name the tree already gave it (Owner_140BBA6D0::GetChild), else protoc's
            acc = mname.split('::')[-1] if not consistency.placeholder(mname) else 'mutable_%s' % f['name']
            publics.append('    %s* %s();   // 0x%016X' % (vtype, acc, f['mutable']))
            arg = '%s()' % acc
            f['read'] = '%s(input, %s)' % (rname, arg)
    off = 0x10 + 4 * nwords + 4
    priv = methods + ['', '    ::google::protobuf::UnknownFieldSet _unknown_fields_;',
                      '    ::google::protobuf::uint32 _has_bits_[%d];' % nwords, '    mutable int _cached_size_;']
    for f in sorted(fs, key=lambda f: f['off']):
        while off % f.get('align', f['size']):
            off += 1
        if f['off'] != off:
            raise ValueError('field at +0x%X after +0x%X: a gap pbgen does not lay out yet' % (f['off'], off))
        priv.append('    %s %s_;' % (f['ctype'], f['name']))
        off += f['size']
        if f['kind'] == 'reprim' and f['packed']:
            # protoc gives a packed field the size its last serialization measured
            priv.append('    mutable int _%s_cached_byte_size_;' % f['name'])
            off += 4
    body = src.split('\n// the constructor', 1)[0]
    body = re.sub(r'(bool MergePartialFromCodedStream\([^)]*\));\s*//\s*0x[0-9A-Fa-f]+', r'\1;', body)
    body = body.replace('    ::google::protobuf::UnknownFieldSet _unknown_fields_;\n', '\n'.join(priv) + '\n')
    body = body.replace('public:\n    ' + cls + '();',
                        'public:\n    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() '
                        '{ return &_unknown_fields_; }\n' + ''.join(p + '\n' for p in publics) + '\n    ' + cls + '();', 1)
    head = [l for l in body.splitlines() if l.startswith('#include')]
    rest = '\n'.join(l for l in body.splitlines() if not l.startswith('#include') and not l.startswith('// A protobuf')
                     and not l.startswith('// destructor from'))
    incs = ['#include "google/protobuf/io/coded_stream.h"'] + head + [
        '#include "google/protobuf/wire_format_lite.h"'] + sorted(incs_extra) + ['#include "google/protobuf/wire_format.h"']
    out = ['// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by',
           '// tools/pbgen.py from the fields the original reads).']
    out += list(dict.fromkeys(incs)) + [''] + list(dict.fromkeys(decls)) + [''] + \
        [e + '\n' for e in enums] + [rest.strip(), '']
    # protoc 2.6.1 (cpp_message.cc): the cutoff is 127 or 16383, whichever covers the largest tag
    maxtag = max(f['tag'] for f in fs)
    cutoff = 127 if maxtag <= 127 else 16383 if maxtag <= 16383 else maxtag
    out.append('// 0x%016X' % va)
    out.append('bool %s::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)' % cls)
    out += ['{', '#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure', '  ::google::protobuf::uint32 tag;',
            '  for (;;) {', '    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(%d);' % cutoff,
            '    tag = p.first;', '    if (!p.second) goto handle_unusual;',
            '    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {']
    for i, f in enumerate(byn):
        n, nm = f['tag'] >> 3, f['name']
        rep = f['kind'] == 'repeated' or (f['kind'] == 'reprim' and not f['packed'])
        out.append('      // %s %s %s = %d%s;' % ('repeated' if f['kind'] in ('repeated', 'reprim') else 'optional', f['ptype'],
                                              nm, n, ' [packed = true]' if f.get('packed') else ''))
        out.append('      case %d: {' % n)
        out.append('        if (tag == %d) {' % f['tag'])
        if i > 0 or rep:
            out.append('         parse_%s:' % nm)
        if f['kind'] == 'enum':
            out += ['          int value;',
                    '          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<',
                    '                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(',
                    '                 input, &value)));',
                    '          if (%s_IsValid(value)) {' % f['etype'],
                    '            set_%s(static_cast< %s >(value));' % (nm, f['etype']),
                    '          } else {',
                    '            mutable_unknown_fields()->AddVarint(%d, value);' % n,
                    '          }']
        else:
            out.append('          DO_((%s));' % f['read'] if f['kind'] in ('scalar', 'reprim') else '          DO_(%s);' % f['read'])
        if f.get('read2'):
            out.append('          DO_(%s);' % f['read2'])
        if f['kind'] == 'scalar':
            out.append('          set_has_%s();' % nm)
        if f['kind'] == 'reprim':
            out += ['        } else if (tag == %d) {' % f['alt_tag'], '          DO_((%s));' % f['alt_read']]
        out += ['        } else {', '          goto handle_unusual;', '        }']
        if rep:
            out.append('        if (input->ExpectTag(%d)) goto parse_%s;' % (f['tag'], nm))
        if i + 1 < len(byn):
            out.append('        if (input->ExpectTag(%d)) goto parse_%s;' % (byn[i + 1]['tag'], byn[i + 1]['name']))
        else:
            out.append('        if (input->ExpectAtEnd()) goto success;')
        out += ['        break;', '      }', '']
    out += ['      default: {', '      handle_unusual:', '        if (tag == 0 ||',
            '            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==',
            '            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {',
            '          goto success;', '        }',
            '        DO_(::google::protobuf::internal::WireFormat::SkipField(',
            '              input, tag, mutable_unknown_fields()));',
            '        break;', '      }', '    }', '  }', 'success:', '  return true;', 'failure:', '  return false;',
            '#undef DO_', '}', '']
    dst = os.path.join(ROOT, 'work', '%X' % va, 'pbgen_draft.cpp')
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, 'w').write('\n'.join(out))
    print('wrote %s (%s, %d field(s), class from %s)' % (os.path.relpath(dst, ROOT), cls, len(fs),
                                                         path if path.startswith('vtable') else os.path.relpath(path, ROOT)))


if __name__ == '__main__':
    if len(sys.argv) != 2:
        die(__doc__)
    try:
        generate(int(sys.argv[1], 16))
    except ValueError as e:
        die(str(e))
