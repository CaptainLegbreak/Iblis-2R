"""Generated protobuf 2.6 MergeFrom wrappers whose only field work is a string append.

Two shapes are handled:
  * a message whose only operation after GOOGLE_CHECK_NE is one string append
    (the 323-byte shape);
  * a message with one scalar field (has-bit 0) and one string append
    (the 344/346-byte shapes).

Both shapes use the CHECK_NE logging template from protobuf_mergefrom.py.

  python contrib/families/protobuf_mergefrom_string.py scan
  python contrib/families/protobuf_mergefrom_string.py gen VA [form]
  python contrib/families/protobuf_mergefrom_string.py forms VA
"""
import json, re, sys
import capstone
from familylib import image, functions, taken, short, full, BASE
import protobuf_mergefrom as pm

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

COND_STR = 0x1417487E8
APPEND = 0x14005F130
SKIP = {0x14156DEB0, 0x14157AA18}
FORMS = ['method', 'call']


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
    if not ins or not any(rip_target(i) == COND_STR for i in ins):
        return None
    file_str, line = file_and_line(ins, img)
    if file_str is None or line is None:
        return None
    appends = [j for j, i in enumerate(ins) if i.mnemonic == 'call' and i.op_str.lower() == hex(APPEND)]
    if len(appends) != 2:
        return None
    ai = appends[-1]
    direct = set()
    for i in ins:
        if i.mnemonic == 'call' and i.op_str.startswith('0x'):
            t = int(i.op_str, 16)
            if t not in SKIP:
                direct.add(t)
    if direct not in ({APPEND, 0x140A6BF50, 0x140BB4BD0},):
        return None
    if ai < 3:
        return None
    a, b, c, d = ins[ai - 3:ai + 1]
    m1 = re.fullmatch(r'r8, qword ptr \[(\w+?) \+ 0x10\]', a.op_str) if a.mnemonic == 'mov' else None
    m2 = re.fullmatch(r'rcx, \[(\w+?) \+ 8\]', b.op_str) if b.mnemonic == 'lea' else None
    m3 = re.fullmatch(r'rdx, qword ptr \[(\w+?) \+ 8\]', c.op_str) if c.mnemonic == 'mov' else None
    if not (m1 and m2 and m3 and d.mnemonic == 'call'):
        return None
    src, dst = m1.group(1), m2.group(1)
    if src == dst or {src, dst} != {'rbp', 'rsi'} or m3.group(1) != src:
        return None
    # append must be the final call before the cookie check
    tail_calls = [j for j in range(ai + 1, len(ins)) if ins[j].mnemonic == 'call']
    if any(ins[j].op_str.startswith('0x') and int(ins[j].op_str, 16) not in SKIP for j in tail_calls):
        return None
    # body starts after the last log-message release call; the append pattern is the tail
    fi = None
    for j, i in enumerate(ins[:ai]):
        if i.mnemonic == 'call' and i.op_str == 'qword ptr [r8 + 0x20]':
            fi = j
    if fi is None:
        return None
    body = ins[fi + 1:ai - 3]
    allowed = {'mov', 'movzx', 'test', 'je', 'shr', 'or', 'movss', 'movsd'}
    if any(i.mnemonic not in allowed for i in body):
        return None
    fields = []
    if body:
        ors = [j for j, i in enumerate(body) if i.mnemonic == 'or']
        if not ors:
            return None
        hbs = set()
        bits = set()
        offs = set()
        for j in ors:
            mo = re.fullmatch(r'dword ptr \[(%s) \+ (0x[0-9a-f]+)\], ([0-9]+|0x[0-9a-f]+)$' % dst, body[j].op_str)
            if not mo or j < 1 or j + 1 >= len(body):
                return None
            hb = int(mo.group(2), 16)
            mask = int(mo.group(3), 0)
            if mask == 0 or mask & (mask - 1):
                return None
            bit = mask.bit_length() - 1
            if bit >= 8:
                return None
            hbs.add(hb)
            if bit in bits:
                return None
            bits.add(bit)
            load, store = body[j - 1], body[j + 1]
            kind = None
            fo = None
            if load.mnemonic == 'mov':
                mm = re.fullmatch(r'(eax|ecx|edx|rax|rcx|rdx), (dword|qword) ptr \[(%s) \+ (0x[0-9a-f]+)\]$' % src, load.op_str)
                if mm:
                    reg, width, fo = mm.group(1), mm.group(2), int(mm.group(4), 16)
                    kind = 'u32' if width == 'dword' else 'u64'
                    if store.mnemonic != 'mov' or store.op_str != '%s ptr [%s + 0x%x], %s' % (width, dst, fo, reg):
                        return None
            elif load.mnemonic == 'movzx':
                mm = re.fullmatch(r'(eax|ecx), (byte|word) ptr \[(%s) \+ (0x[0-9a-f]+)\]$' % src, load.op_str)
                if mm:
                    reg, width, fo = mm.group(1), mm.group(2), int(mm.group(4), 16)
                    kind = 'u8' if width == 'byte' else 'u16'
                    low = {'eax': 'al', 'ecx': 'cl'}[reg]
                    if store.mnemonic != 'mov' or store.op_str != '%s ptr [%s + 0x%x], %s' % (width, dst, fo, low):
                        return None
            elif load.mnemonic in ('movss', 'movsd'):
                width = 'dword' if load.mnemonic == 'movss' else 'qword'
                mm = re.fullmatch(r'xmm0, %s ptr \[(%s) \+ (0x[0-9a-f]+)\]$' % (width, src), load.op_str)
                if mm:
                    fo = int(mm.group(2), 16)
                    kind = 'f32' if width == 'dword' else 'f64'
                    if store.mnemonic != load.mnemonic or store.op_str != '%s ptr [%s + 0x%x], xmm0' % (width, dst, fo):
                        return None
            if kind is None or fo is None or fo in offs:
                return None
            width_n = {'u8': 1, 'u16': 2, 'u32': 4, 'u64': 8, 'f32': 4, 'f64': 8}[kind]
            if fo % width_n:
                return None
            offs.add(fo)
            fields.append({'hb': hb, 'mask': mask, 'bit': bit, 'off': fo, 'kind': kind})
        if len(hbs) != 1:
            return None
        hb = next(iter(hbs))
        if hb % 4 or body[0].mnemonic != 'mov':
            return None
        if not re.fullmatch(r'(eax|ecx), dword ptr \[(%s) \+ (0x%x)\]$' % (src, hb), body[0].op_str):
            return None
        for f in fields:
            f['hb'] = hb
            if f['off'] < hb + 4:
                return None
        fields.sort(key=lambda f: f['bit'])
    return {'file': file_str, 'line': line, 'src': src, 'dst': dst, 'fields': fields}


def gen(va, parsed, form='method'):
    V = full(va)
    M = 'Message_%s' % V
    prefix = pm.gen(va, parsed['file'], parsed['line']).split('struct Message_')[0]
    prefix = prefix.replace('from contrib/families/protobuf_mergefrom.py',
                            'from contrib/families/protobuf_mergefrom_string.py')
    extra = '''
struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    %s
};
''' % ('void Append(const ProtoString_Typed& from)\n    {\n        sub_000000014005F130(this, from.pData, from.nSize);\n    }' if form == 'method' else '')
    prefix = prefix + extra
    fields = parsed['fields']
    TYPES = {'u8': 'unsigned char', 'u16': 'unsigned short', 'u32': 'unsigned int',
             'u64': 'unsigned long long', 'f32': 'float', 'f64': 'double'}
    lines = ['struct %s' % M, '{', '    unsigned char head[8];', '    ProtoString_Typed field_8;']
    cur = 0x30
    if fields:
        hb = fields[0]['hb']
        if hb < cur:
            return None
        if hb > cur:
            lines.append('    unsigned char pad_%x[%d];' % (cur, hb - cur))
            cur = hb
        maxbit = max(f['bit'] for f in fields)
        lines.append('    union')
        lines.append('    {')
        lines.append('        unsigned int has_bits;')
        lines.append('        struct')
        lines.append('        {')
        for bit in range(maxbit + 1):
            lines.append('            unsigned int b%d : 1;' % bit)
        lines.append('        } bits;')
        lines.append('    };')
        cur += 4
        for f in sorted(fields, key=lambda x: x['off']):
            if f['off'] < cur:
                return None
            if f['off'] > cur:
                lines.append('    unsigned char pad_%x[%d];' % (cur, f['off'] - cur))
                cur = f['off']
            ty = TYPES[f['kind']]
            lines.append('    %s f_%x;' % (ty, f['off']))
            cur += {'u8': 1, 'u16': 2, 'u32': 4, 'u64': 8, 'f32': 4, 'f64': 8}[f['kind']]
        for f in sorted(fields, key=lambda x: x['off']):
            ty = TYPES[f['kind']]
            lines.append('    void set_%x(%s v) { has_bits |= %du; f_%x = v; }' % (f['off'], ty, f['mask'], f['off']))
    lines.append('    void MergeFrom(const %s& from);' % M)
    lines.append('};')
    lines.append('')
    lines.append('// 0x%s' % V)
    lines.append('void %s::MergeFrom(const %s& from)' % (M, M))
    lines.append('{')
    lines.append('#line %d %s' % (parsed['line'], json.dumps(parsed['file'])))
    lines.append('    GOOGLE_CHECK_NE(&from, this);')
    if fields:
        lines.append('    if (from.has_bits & 0xffu)')
        lines.append('    {')
        for f in fields:
            bit = f['bit']
            cond = 'from.has_bits & 1u' if bit == 0 else 'from.bits.b%d' % bit
            lines.append('        if (%s)' % cond)
            lines.append('        {')
            lines.append('            set_%x(from.f_%x);' % (f['off'], f['off']))
            lines.append('        }')
        lines.append('    }')
    if form == 'method':
        lines.append('    field_8.Append(from.field_8);')
    else:
        lines.append('    sub_000000014005F130(&this->field_8, from.field_8.pData, from.field_8.nSize);')
    lines.append('}')
    return prefix + '\n'.join(lines) + '\n'


def get_va(v):
    ln = next(e[1] for e in functions() if int(e[0], 16) == v)
    return ln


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
    elif sys.argv[1:2] == ['forms']:
        print(' '.join(FORMS))
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = get_va(v)
        p = parse(img, v, ln)
        if not p:
            sys.exit('0x%X is not a string protobuf MergeFrom wrapper of the handled shape' % v)
        form = sys.argv[3] if len(sys.argv) > 3 else FORMS[0]
        out = gen(v, p, form)
        if out is None:
            sys.exit('0x%X layout cannot be generated' % v)
        print(out, end='')
    else:
        sys.exit(__doc__)
