"""Generated protobuf 2.6 MergeFrom wrappers with pointer string fields.

These are the CHECK_NE wrappers whose string fields are pointers to a shared
ProtoString singleton (g_141CFBD30). A present string field is given its own
ProtoString on first use, then assigned with sub_1400648B0. Scalar fields use
the same has_/set_ accessor shape as protobuf_mergefrom_string.py.

  python contrib/families/protobuf_mergefrom_string_arena.py scan
  python contrib/families/protobuf_mergefrom_string_arena.py gen VA [form]
  python contrib/families/protobuf_mergefrom_string_arena.py forms VA
"""
import json, re, sys
import capstone
from familylib import image, functions, taken, short, full, BASE
import protobuf_mergefrom as pm

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

COND_STR = 0x14165BDF8
APPEND = 0x14005EEE0
STR_ASSIGN = 0x1400648B0
SKIP = {0x1414DF870, 0x1414E816C}
ALLOWED_CALLS = {APPEND, 0x1409F2240, 0x140B3AC60, STR_ASSIGN}
FORMS = ['method', 'call']
TYPES = {'u8': ('unsigned char', 1), 'u16': ('unsigned short', 2),
         'u32': ('unsigned int', 4), 'u64': ('unsigned long long', 8),
         'f32': ('float', 4), 'f64': ('double', 8), 'str': ('ProtoString_14132B2C0*', 8)}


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
        if i.mnemonic == 'lea' and '[rip' in i.op_str and rt is not None:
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
    if not direct or direct - ALLOWED_CALLS or STR_ASSIGN not in direct:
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
    tail_calls = [j for j in range(ai + 1, len(ins)) if ins[j].mnemonic == 'call']
    if any(ins[j].op_str.startswith('0x') and int(ins[j].op_str, 16) not in SKIP for j in tail_calls):
        return None
    fi = None
    for j, i in enumerate(ins[:ai]):
        if i.mnemonic == 'call' and i.op_str == 'qword ptr [r8 + 0x20]':
            fi = j
    if fi is None:
        return None
    body = ins[fi + 1:ai - 3]
    allowed = {'mov', 'movzx', 'test', 'je', 'shr', 'or', 'movss', 'movsd', 'cmp', 'jne',
               'lea', 'call', 'add', 'xor', 'jmp'}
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
            if kind is None:
                # pointer string field: argument loaded, then flag set, then empty-string check
                mm = re.fullmatch(r'(rbx|r12|r13|r14|r15|rdi|rbp), qword ptr \[(%s) \+ (0x[0-9a-f]+)\]$' % src, load.op_str)
                if not mm:
                    return None
                fo = int(mm.group(3), 16)
                if load.mnemonic != 'mov' or store.mnemonic != 'mov':
                    return None
                mo2 = re.fullmatch(r'(rcx|rax|rdx), qword ptr \[(%s) \+ (0x[0-9a-f]+)\]$' % dst, store.op_str)
                if not mo2 or int(mo2.group(3), 16) != fo:
                    return None
                kind = 'str'
            if fo is None or fo in offs:
                return None
            width_n = TYPES[kind][1]
            if fo % width_n:
                return None
            if kind == 'str':
                # must have a matching assign call later in this field block
                if not any(body[k].mnemonic == 'call' and body[k].op_str.lower() == hex(STR_ASSIGN)
                           for k in range(j + 2, min(len(body), j + 45))):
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
                            'from contrib/families/protobuf_mergefrom_string_arena.py')
    extra = '''
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct ProtoString_Typed
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    %s
};
''' % ('void Append(const ProtoString_Typed& from)\n    {\n        sub_000000014005EEE0(this, from.pData, from.nSize);\n    }' if form == 'method' else '')
    prefix = prefix + extra
    fields = parsed['fields']
    lines = ['struct %s' % M, '{', '    unsigned char head[8];', '    ProtoString_Typed field_8;']
    cur = 0x30
    if fields:
        hb = fields[0]['hb']
        if hb < cur:
            return None
        if hb > cur:
            lines.append('    unsigned char pad_%x[%d];' % (cur, hb - cur))
            cur = hb
        lines.append('    unsigned int has_bits;')
        cur += 4
        for f in sorted(fields, key=lambda x: x['off']):
            if f['off'] < cur:
                return None
            if f['off'] > cur:
                lines.append('    unsigned char pad_%x[%d];' % (cur, f['off'] - cur))
                cur = f['off']
            ty, width = TYPES[f['kind']]
            lines.append('    %s f_%x;' % (ty, f['off']))
            cur += width
        for f in fields:
            lines.append('    bool has_%x() const { return (has_bits & %du) != 0; }' % (f['off'], f['mask']))
        for f in sorted(fields, key=lambda x: x['off']):
            ty, width = TYPES[f['kind']]
            if f['kind'] == 'str':
                lines.append('    void set_%x(ProtoString_14132B2C0* pValue)' % f['off'])
                lines.append('    {')
                lines.append('        has_bits |= %du;' % f['mask'])
                lines.append('        if (f_%x == g_0000000141CFBD30)' % f['off'])
                lines.append('        {')
                lines.append('            f_%x = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();' % f['off'])
                lines.append('        }')
                lines.append('        ProtoString_14132B2C0* pString = f_%x;' % f['off'])
                lines.append('        if (pString != pValue)')
                lines.append('        {')
                lines.append('            sub_00000001400648B0(pString, pValue->pData, pValue->nSize);')
                lines.append('        }')
                lines.append('    }')
            else:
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
            lines.append('        if (from.has_%x())' % f['off'])
            lines.append('        {')
            lines.append('            set_%x(from.f_%x);' % (f['off'], f['off']))
            lines.append('        }')
        lines.append('    }')
    if form == 'method':
        lines.append('    field_8.Append(from.field_8);')
    else:
        lines.append('    sub_000000014005EEE0(&this->field_8, from.field_8.pData, from.field_8.nSize);')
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
            sys.exit('0x%X is not a handled string-arena protobuf MergeFrom wrapper' % v)
        form = sys.argv[3] if len(sys.argv) > 3 else FORMS[0]
        out = gen(v, p, form)
        if out is None:
            sys.exit('0x%X layout cannot be generated' % v)
        print(out, end='')
    else:
        sys.exit(__doc__)
