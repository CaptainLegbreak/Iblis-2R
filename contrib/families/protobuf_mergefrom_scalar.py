"""Generated protobuf 2.6 MergeFrom wrappers with scalar fields.

These are the generated .pb.cc MergeFrom methods whose fields are all scalar
(byte, dword, qword) and whose only non-scaffold call is the Message base
metadata merge 0x140A7CDE0.  The CHECK_NE wrapper and stack layout match
protobuf_mergefrom.py; the field copy loop is rebuilt from the has-bits words
and the load/or/store triples.

  python contrib/families/protobuf_mergefrom_scalar.py scan
  python contrib/families/protobuf_mergefrom_scalar.py gen VA
"""
import json, re, sys
import capstone
from familylib import image, functions, taken, short, full, BASE
import protobuf_mergefrom as pm

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

COND_STR = 0x1417487E8
META_MERGE = 0x140A7CDE0
SKIP = {0x14156DEB0, 0x14157AA18}
TYPES = {
    'u8': ('unsigned char', 1),
    'u16': ('unsigned short', 2),
    'u32': ('unsigned int', 4),
    'u64': ('unsigned long long', 8),
    'f32': ('float', 4),
    'f64': ('double', 8),
}


def rip_target(i):
    m = re.search(r'rip ([+-]) (0x[0-9a-f]+)', i.op_str)
    if not m:
        return None
    d = int(m.group(2), 16)
    return i.address + i.size + (d if m.group(1) == '+' else -d)


def file_and_line(ins, img):
    file_str = None
    line = None
    for i in ins:
        rt = rip_target(i)
        if i.mnemonic == 'lea' and i.op_str.startswith('rcx, [rip') and rt is not None:
            try:
                s = img.cstr(rt - BASE, 200)
            except Exception:
                s = ''
            if s.endswith('.pb.cc') and s.startswith('D:\\jenkins\\'):
                file_str = s
        if i.mnemonic == 'mov' and 'dword ptr [rsp + 0x40]' in i.op_str:
            try:
                line = int(i.op_str.split(', ')[-1], 0)
            except Exception:
                pass
    return file_str, line


def parse(img, va, ln):
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    if not any(rip_target(i) == COND_STR for i in ins):
        return None
    file_str, line = file_and_line(ins, img)
    if file_str is None or line is None:
        return None
    fi = None
    for j, i in enumerate(ins):
        if i.mnemonic == 'call' and i.op_str == 'qword ptr [r8 + 0x20]':
            fi = j
    if fi is None:
        return None
    body = ins[fi + 1:]
    calls = set()
    ci = None
    for j, i in enumerate(body):
        if i.mnemonic == 'call' and i.op_str.startswith('0x'):
            t = int(i.op_str, 16)
            if t == META_MERGE:
                ci = j
            elif t not in SKIP:
                calls.add(t)
    if calls or ci is None or ci < 2:
        return None
    if body[ci - 2].mnemonic != 'lea' or body[ci - 2].op_str != 'rdx, [rbp + 8]':
        return None
    if body[ci - 1].mnemonic != 'lea' or body[ci - 1].op_str != 'rcx, [rsi + 8]':
        return None
    fields = []
    seen_bits = set()
    seen_offs = set()
    for j, i in enumerate(body[:ci - 2]):
        if i.mnemonic != 'or':
            continue
        m = re.match(r'dword ptr \[rsi \+ (0x[0-9a-f]+)\], (0x[0-9a-f]+|\d+)$', i.op_str)
        if not m:
            return None
        has_off = int(m.group(1), 16)
        mask = int(m.group(2), 0)
        if has_off != 0x10 or mask == 0 or (mask & (mask - 1)):
            return None
        bit = mask.bit_length() - 1
        if bit >= 32 or bit in seen_bits or j == 0 or j + 1 >= len(body):
            return None
        prev, nxt = body[j - 1], body[j + 1]
        kind = None
        off = None
        if prev.mnemonic == 'mov' and nxt.mnemonic == 'mov':
            ml = re.match(r'rax, qword ptr \[rbp \+ (0x[0-9a-f]+)\]$', prev.op_str)
            ms = re.match(r'qword ptr \[rsi \+ (0x[0-9a-f]+)\], rax$', nxt.op_str)
            if ml and ms:
                kind, off = 'u64', int(ml.group(1), 16)
                if int(ms.group(1), 16) != off:
                    return None
            if kind is None:
                ml = re.match(r'eax, dword ptr \[rbp \+ (0x[0-9a-f]+)\]$', prev.op_str)
                ms = re.match(r'dword ptr \[rsi \+ (0x[0-9a-f]+)\], eax$', nxt.op_str)
                if ml and ms:
                    kind, off = 'u32', int(ml.group(1), 16)
                    if int(ms.group(1), 16) != off:
                        return None
        if kind is None and prev.mnemonic == 'movzx' and nxt.mnemonic == 'mov':
            ml = re.match(r'eax, byte ptr \[rbp \+ (0x[0-9a-f]+)\]$', prev.op_str)
            ms = re.match(r'byte ptr \[rsi \+ (0x[0-9a-f]+)\], al$', nxt.op_str)
            if ml and ms:
                kind, off = 'u8', int(ml.group(1), 16)
                if int(ms.group(1), 16) != off:
                    return None
        if kind is None and prev.mnemonic == 'movzx' and nxt.mnemonic == 'mov':
            ml = re.match(r'eax, word ptr \[rbp \+ (0x[0-9a-f]+)\]$', prev.op_str)
            ms = re.match(r'word ptr \[rsi \+ (0x[0-9a-f]+)\], ax$', nxt.op_str)
            if ml and ms:
                kind, off = 'u16', int(ml.group(1), 16)
                if int(ms.group(1), 16) != off:
                    return None
        if kind is None and prev.mnemonic == 'movss' and nxt.mnemonic == 'movss':
            ml = re.match(r'xmm0, dword ptr \[rbp \+ (0x[0-9a-f]+)\]$', prev.op_str)
            ms = re.match(r'dword ptr \[rsi \+ (0x[0-9a-f]+)\], xmm0$', nxt.op_str)
            if ml and ms:
                kind, off = 'f32', int(ml.group(1), 16)
                if int(ms.group(1), 16) != off:
                    return None
        if kind is None and prev.mnemonic == 'movsd' and nxt.mnemonic == 'movsd':
            ml = re.match(r'xmm0, qword ptr \[rbp \+ (0x[0-9a-f]+)\]$', prev.op_str)
            ms = re.match(r'qword ptr \[rsi \+ (0x[0-9a-f]+)\], xmm0$', nxt.op_str)
            if ml and ms:
                kind, off = 'f64', int(ml.group(1), 16)
                if int(ms.group(1), 16) != off:
                    return None
        if kind is None or off is None or off in seen_offs:
            return None
        width = TYPES[kind][1]
        if off < 0x14 or off % width or off < 0x14 + 0:
            return None
        seen_bits.add(bit)
        seen_offs.add(off)
        fields.append({'bit': bit, 'mask': mask, 'off': off, 'kind': kind})
    fields.sort(key=lambda f: f['bit'])
    for a, b in zip(fields, fields[1:]):
        if a['bit'] == b['bit']:
            return None
    return {'file': file_str, 'line': line, 'fields': fields}


def gen(va, parsed):
    V = full(va)
    M = 'Message_%s' % V
    prefix = pm.gen(va, parsed['file'], parsed['line']).split('struct Message_')[0]
    prefix = prefix.replace('from contrib/families/protobuf_mergefrom.py', 'from contrib/families/protobuf_mergefrom_scalar.py')
    prefix = prefix.replace('struct CRITICAL_SECTION;',
                            'void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0\n\nstruct CRITICAL_SECTION;', 1)
    fields = parsed['fields']
    by_off = sorted(fields, key=lambda f: f['off'])
    pad = []
    cur = 0x14
    for f in by_off:
        if f['off'] < cur:
            return None
        if f['off'] > cur:
            pad.append('    unsigned char pad_%x[%d];' % (cur, f['off'] - cur))
            cur = f['off']
        ty, width = TYPES[f['kind']]
        pad.append('    %s f_%x;' % (ty, f['off']))
        cur += width
    setters = []
    for f in fields:
        ty, width = TYPES[f['kind']]
        setters.append('    void set_%x(%s v) { has_bits |= %du; f_%x = v; }'
                       % (f['off'], ty, f['mask'], f['off']))
    lines = []
    lines.append('struct %s' % M)
    lines.append('{')
    lines.append('    unsigned char head[8];')
    lines.append('    unsigned char internal_metadata[8];')
    lines.append('    unsigned int has_bits;')
    lines.extend(pad)
    lines.extend(setters)
    lines.append('    void MergeFrom(const %s& from);' % M)
    lines.append('};')
    lines.append('')
    lines.append('// 0x%s' % V)
    lines.append('void %s::MergeFrom(const %s& from)' % (M, M))
    lines.append('{')
    lines.append('#line %d %s' % (parsed['line'], json.dumps(parsed['file'])))
    lines.append('    GOOGLE_CHECK_NE(&from, this);')
    bits = [f['bit'] for f in fields]
    groups = []
    for bit in bits:
        g = bit // 8
        if not groups or groups[-1][0] != g:
            groups.append([g, []])
        groups[-1][1].append(bit)
    for g, gbits in groups:
        mask = 0xff << (8 * g)
        lines.append('    if (from.has_bits & 0x%xu)' % mask)
        lines.append('    {')
        for bit in gbits:
            f = next(x for x in fields if x['bit'] == bit)
            if bit == 0:
                cond = 'from.has_bits & 1u'
            else:
                cond = '(from.has_bits >> %d) & 1u' % bit
            lines.append('        if (%s)' % cond)
            lines.append('        {')
            lines.append('            set_%x(from.f_%x);' % (f['off'], f['off']))
            lines.append('        }')
        lines.append('    }')
    lines.append('    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);')
    lines.append('}')
    return prefix + '\n'.join(lines) + '\n'


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for e in functions():
            v = int(e[0], 16)
            if short(v) in busy:
                continue
            if parse(img, v, e[1]):
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(e[1] for e in functions() if int(e[0], 16) == v)
        p = parse(img, v, ln)
        if not p:
            sys.exit('0x%X is not a scalar protobuf MergeFrom wrapper of the handled shape' % v)
        out = gen(v, p)
        if out is None:
            sys.exit('0x%X layout cannot be generated' % v)
        print(out, end='')
    else:
        sys.exit(__doc__)
