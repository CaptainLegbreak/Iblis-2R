"""Generated protobuf 2.6 MergeFrom wrappers with message fields.

Handles the 469-byte shape: GOOGLE_CHECK_NE, one has-bits group with scalar
fields, submessage fields (mutable getter + MergeFrom with default fallback),
or string setter calls, then the base metadata merge.

  python contrib/families/protobuf_mergefrom_message.py scan
  python contrib/families/protobuf_mergefrom_message.py gen VA
"""
import json, re, sys
import capstone
from familylib import image, functions, taken, short, full, BASE, registry
import protobuf_mergefrom as pm

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

COND_STR = 0x1417487E8
META_MERGE = 0x140A7CDE0
SKIP = {0x14156DEB0, 0x14157AA18}
SCALAR_TYPES = {
    'u8': ('unsigned char', 1, 'byte ptr'),
    'u16': ('unsigned short', 2, 'word ptr'),
    'u32': ('unsigned int', 4, 'dword ptr'),
    'u64': ('unsigned long long', 8, 'qword ptr'),
    'f32': ('float', 4, 'dword ptr'),
    'f64': ('double', 8, 'qword ptr'),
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
                s = img.cstr(rt - BASE, 240)
            except Exception:
                s = ''
            if s.endswith('.pb.cc') and s.startswith('D:\\jenkins\\'):
                file_str = s
        if i.mnemonic == 'mov' and i.op_str.startswith('dword ptr [rsp + 0x40],'):
            try:
                line = int(i.op_str.split(',')[1].strip(), 0)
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
    meta_i = None
    for j, i in enumerate(ins[fi + 1:], fi + 1):
        if i.mnemonic == 'call' and i.op_str == hex(META_MERGE):
            meta_i = j
            break
    if meta_i is None or meta_i < fi + 4:
        return None
    if ins[meta_i - 2].mnemonic != 'lea' or ins[meta_i - 2].op_str != 'rdx, [rsi + 8]':
        return None
    if ins[meta_i - 1].mnemonic != 'lea' or ins[meta_i - 1].op_str != 'rcx, [rbp + 8]':
        return None
    body = ins[fi + 1:meta_i - 2]
    if not body:
        return None
    # first has-bits group test: mov ecx, [rsi+has]; test cl,cl; je end
    m = re.match(r'ecx, dword ptr \[rsi \+ (0x[0-9a-f]+)\]$', body[0].op_str)
    if body[0].mnemonic != 'mov' or not m:
        return None
    has_off = int(m.group(1), 16)
    if body[1].mnemonic != 'test' or body[1].op_str != 'cl, cl':
        return None
    if body[2].mnemonic != 'je':
        return None
    bidx = 3
    blocks = []
    starts = []
    for j, i in enumerate(body):
        if j < bidx:
            continue
        mm = re.match(r'ecx, dword ptr \[rsi \+ (0x[0-9a-f]+)\]$', i.op_str)
        if i.mnemonic == 'mov' and mm and int(mm.group(1), 16) == has_off:
            starts.append(j)
    if not starts or starts[0] < bidx:
        return None
    if starts[0] > bidx:
        starts.insert(0, bidx)
    starts.append(len(body))
    for a, b in zip(starts, starts[1:]):
        block = body[a:b]
        # bit test: test cl, imm or shr then test ... 1
        ti = None
        bit = None
        for k, i in enumerate(block[:6]):
            if i.mnemonic == 'test':
                ti = k
                mt = re.match(r'(?:cl|al), (0x[0-9a-f]+|\d+)$', i.op_str)
                if not mt:
                    return None
                mask = int(mt.group(1), 0)
                if mask & (mask - 1):
                    return None
                bit = mask.bit_length() - 1
                for q in block[:k]:
                    if q.mnemonic == 'shr':
                        try:
                            bit += int(q.op_str.split(',')[1].strip(), 0)
                        except Exception:
                            return None
                break
        if ti is None or bit is None:
            return None
        ji = None
        for k in range(ti + 1, min(ti + 4, len(block))):
            if block[k].mnemonic == 'je':
                ji = k
                break
        if ji is None:
            return None
        op = block[ji + 1:]
        if not op:
            return None
        blocks.append(parse_op(op))
        if blocks[-1] is None:
            return None
        blocks[-1]['bit'] = bit
    return {'file': file_str, 'line': line, 'has_off': has_off, 'fields': blocks}


def parse_op(op):
    calls = []
    for i in op:
        if i.mnemonic == 'call' and i.op_str.startswith('0x'):
            calls.append((i, int(i.op_str, 16)))
    if len(calls) == 0:
        # scalar field copy: load [rsi+off], or [rbp+has], store [rbp+off]
        src = dst = kind = None
        for i in op:
            ms = re.match(r'(?:(eax|rax|xmm0), (.+) ptr \[rsi \+ (0x[0-9a-f]+)\])$', i.op_str)
            if i.mnemonic == 'mov' and ms:
                rest = ms.group(2)
                dstreg = ms.group(1)
                if dstreg.endswith('rax') or dstreg == 'rax':
                    src = int(ms.group(3), 16); kind = 'u64'
                elif rest == 'qword' and dstreg == 'rax':
                    src = int(ms.group(3), 16); kind = 'u64'
                elif rest == 'dword' and dstreg in ('eax',):
                    src = int(ms.group(3), 16); kind = 'u32'
            if i.mnemonic == 'mov' and src is not None:
                md = re.match(r'%s ptr \[rbp \+ (0x[0-9a-f]+)\], (%s)$' % (SCALAR_TYPES[kind][2], 'rax' if kind == 'u64' else 'eax'), i.op_str)
                if md:
                    dst = int(md.group(1), 16)
            mm = re.match(r'eax, (byte|word) ptr \[rbp \+ (0x[0-9a-f]+)\]$', i.op_str)
            if mm and i.mnemonic == 'movzx':
                src = int(mm.group(2), 16); kind = 'u8' if mm.group(1) == 'byte' else 'u16'
            ms2 = re.match(r'(byte|word) ptr \[rbp \+ (0x[0-9a-f]+)\], (al|ax)$', i.op_str)
            if ms2 and src is not None:
                k2 = 'u8' if ms2.group(1) == 'byte' else 'u16'
                if kind == k2:
                    dst = int(ms2.group(2), 16)
        if src is None or dst is None or src != dst or kind is None:
            return None
        return {'kind': 'scalar', 'off': src, 'type': kind}
    if len(calls) == 1:
        call, target = calls[0]
        ci = op.index(call)
        off = None
        for i in op[:ci]:
            m = re.match(r'rdx, qword ptr \[rsi \+ (0x[0-9a-f]+)\]$', i.op_str)
            if m and i.mnemonic == 'mov':
                off = int(m.group(1), 16)
        if off is None:
            return None
        return {'kind': 'setter', 'off': off, 'target': target}
    if len(calls) == 2:
        (c1, mut), (c2, merge) = calls
        i1 = op.index(c1); i2 = op.index(c2)
        off = None
        gva = None
        for i in op[i1 + 1:i2]:
            m = re.match(r'rdx, qword ptr \[rsi \+ (0x[0-9a-f]+)\]$', i.op_str)
            if m and i.mnemonic == 'mov' and off is None:
                off = int(m.group(1), 16)
            if i.mnemonic == 'mov' and i.op_str.startswith('rax, qword ptr [rip'):
                gva = rip_target(i)
        if off is None or gva is None:
            return None
        return {'kind': 'message', 'off': off, 'mutable': mut, 'merge': merge, 'global': gva}
    return None


def proto_params(text):
    m = re.search(r'\((.*)\)\s*;', text)
    if not m:
        return [], ''
    args = []
    depth = 0
    cur = ''
    for ch in m.group(1):
        if ch == ',' and depth == 0:
            args.append(cur.strip()); cur = ''
        else:
            if ch in '<(':
                depth += 1
            elif ch in '>)':
                depth -= 1
            cur += ch
    if cur.strip():
        args.append(cur.strip())
    types = []
    for a in args:
        if a in ('', 'void', '...'):
            continue
        a = re.sub(r'\s+[A-Za-z_]\w*$', '', a).strip()
        types.append(a)
    return types, text[:m.start()].strip()


def decl_for(reg, va, arity):
    key = '0x%016X' % va
    e = reg.get('functions', {}).get(key)
    if e and e.get('text'):
        text = e['text']
        types, _ = proto_params(text)
        return text + '   // 0x%016X' % va, types, True
    if arity == 1:
        return 'void* sub_%016X(void* pThis);   // 0x%016X' % (va, va), ['void*'], False
    return 'void sub_%016X(void* pThis, const void* pFrom);   // 0x%016X' % (va, va), ['void*', 'const void*'], False


def forward_decls(text):
    out = []
    for name in re.findall(r'(?:const\s+)?([A-Za-z_]\w*)\s*(?:\*|&)', text):
        if name in ('void', 'char', 'int', 'unsigned', 'const'):
            continue
        out.append('struct %s;' % name)
    return out


def cast_arg(expr, ty):
    ty = ty.strip()
    if ty in ('void*', 'const void*', 'void'):
        return expr
    return 'reinterpret_cast<%s>(%s)' % (ty, expr)


def gen(va, parsed):
    V = full(va)
    M = 'Message_%s' % V
    prefix = pm.gen(va, parsed['file'], parsed['line']).split('struct Message_')[0]
    prefix = '// iblis: std:c++17\n' + prefix
    prefix = prefix.replace('struct CRITICAL_SECTION;',
                            'void sub_0000000140A7CDE0(void* pTo, const void* pFrom);   // 0x0000000140A7CDE0\n\nstruct CRITICAL_SECTION;', 1)
    reg = registry()
    fields = parsed['fields']
    has_off = parsed['has_off']
    # build field layout
    by_off = sorted(fields, key=lambda f: f['off'])
    ftypes = {}
    for f in fields:
        if f['kind'] == 'scalar':
            ftypes[f['off']] = SCALAR_TYPES[f['type']][0]
        else:
            ftypes[f['off']] = 'void*'
    pad = []
    cur = has_off + 4
    for off in sorted(ftypes):
        if off < cur:
            return None
        if off > cur:
            pad.append('    unsigned char pad_%x[%d];' % (cur, off - cur))
            cur = off
        ty = ftypes[off]
        if ty == 'void*':
            pad.append('    void* f_%x;' % off)
            cur += 8
        else:
            width = next(SCALAR_TYPES[k][1] for k, v in SCALAR_TYPES.items() if v[0] == ty)
            pad.append('    %s f_%x;' % (ty, off))
            cur += width
    # struct methods
    methods = []
    for f in sorted(fields, key=lambda x: x['bit']):
        off = f['off']
        mask = 1 << f['bit']
        methods.append('    bool has_%x() const { return (has_bits & %du) != 0; }' % (off, mask))
        if f['kind'] == 'scalar':
            methods.append('    void set_%x(%s v) { has_bits |= %du; f_%x = v; }' % (off, ftypes[off], mask, off))
    # helper declarations in encounter order
    decls = []
    seen_decls = set()
    seen_fwd = set()
    seen_structs = set()
    globals = {}
    defaults = {}
    casts = {}
    member_classes = set()
    for f in sorted(fields, key=lambda x: x['bit']):
        if f['kind'] == 'setter':
            t = f['target']
            if t not in casts:
                d, types, verified = decl_for(reg, t, 2)
                casts[t] = (d, types, verified)
                decls.append(d)
        elif f['kind'] == 'message':
            for t, arity in ((f['mutable'], 1), (f['merge'], 2)):
                if t in casts:
                    continue
                if arity == 2:
                    key = '0x%016X' % t
                    e = reg.get('functions', {}).get(key)
                    if e and e.get('name', '').endswith('::MergeFrom'):
                        cls = e['name'].split('::')[0]
                        casts[t] = ('member', cls)
                        if cls not in member_classes:
                            member_classes.add(cls)
                            sig = e['text'].rstrip().rstrip(';')
                            decls.append('struct %s\n{\n    void MergeFrom(const %s& from);\n};\n__declspec(noinline)\n%s   // 0x%016X\n{\n}' % (cls, cls, sig, t))
                    else:
                        casts[t] = None
                        sv = 'SubMerge_%X' % t
                        if sv not in seen_structs:
                            seen_structs.add(sv)
                            decls.append('struct %s\n{\n    void sub_%016X(const void* pFrom);   // 0x%016X\n};' % (sv, t, t))
                else:
                    d, types, verified = decl_for(reg, t, 1)
                    casts[t] = (d, types, verified)
                    decls.append(d)
            g = f['global']
            globals[g] = True
    # forward declarations for registry prototype types
    fwd = []
    for d in decls:
        for x in forward_decls(d.split('//')[0]):
            if x not in seen_fwd:
                seen_fwd.add(x); fwd.append(x)
    # globals and default structs
    gdecls = []
    gdefs = []
    for g in sorted(globals):
        key = '0x%016X' % g
        e = reg.get('data', {}).get(key)
        text = e.get('text') if e else None
        if not text:
            text = 'extern void* g_%016X;' % g
        gdecls.append(text + '   // 0x%016X' % g)
        offs = sorted({f['off'] for f in fields if f.get('global') == g})
        lines = ['struct Default_%X' % g, '{']
        cur = 0
        for off in offs:
            if off > cur:
                lines.append('    unsigned char pad_%x[%d];' % (cur, off - cur))
            lines.append('    void* f_%x;' % off)
            cur = off + 8
        lines.append('};')
        gdefs.append('\n'.join(lines))
    for d in gdecls:
        for x in forward_decls(d.split('//')[0]):
            if x not in seen_fwd:
                seen_fwd.add(x); fwd.append(x)
    # body
    lines = []
    lines.append('struct %s' % M)
    lines.append('{')
    lines.append('    unsigned char head[8];')
    lines.append('    unsigned char internal_metadata[8];')
    lines.append('    unsigned int has_bits;')
    lines.extend(pad)
    lines.extend(methods)
    lines.append('    void MergeFrom(const %s& from);' % M)
    lines.append('};')
    lines.append('')
    lines.append('// 0x%s' % V)
    lines.append('void %s::MergeFrom(const %s& from)' % (M, M))
    lines.append('{')
    lines.append('#line %d %s' % (parsed['line'], json.dumps(parsed['file'])))
    lines.append('    GOOGLE_CHECK_NE(&from, this);')
    groups = []
    for f in sorted(fields, key=lambda x: x['bit']):
        g = f['bit'] // 8
        if not groups or groups[-1][0] != g:
            groups.append([g, []])
        groups[-1][1].append(f)
    for g, gfs in groups:
        lines.append('    if (from.has_bits & 0x%xu)' % (0xff << (8 * g)))
        lines.append('    {')
        for f in gfs:
            off = f['off']
            lines.append('        if (from.has_%x())' % off)
            lines.append('        {')
            if f['kind'] == 'scalar':
                lines.append('            set_%x(from.f_%x);' % (off, off))
            elif f['kind'] == 'setter':
                d, types, verified = casts[f['target']]
                a1 = cast_arg('this', types[0]) if types else 'this'
                a2 = cast_arg('from.f_%x' % off, types[1]) if len(types) > 1 else 'from.f_%x' % off
                lines.append('            sub_%016X(%s, %s);' % (f['target'], a1, a2))
            elif f['kind'] == 'message':
                mut = f['mutable']; merge = f['merge']
                c = casts[mut]
                if c is None:
                    return None
                d, types, verified = c
                a1 = cast_arg('this', types[0]) if types else 'this'
                ret = 'sub_%016X(%s)' % (mut, a1)
                arg = 'from.f_%x ? from.f_%x : reinterpret_cast<Default_%X*>(g_%016X)->f_%x' % (off, off, f['global'], f['global'], off)
                mc = casts[merge]
                if isinstance(mc, tuple) and mc[0] == 'member':
                    cls = mc[1]
                    lines.append('            reinterpret_cast<%s*>(%s)->MergeFrom(*reinterpret_cast<%s*>(%s));' % (cls, ret, cls, arg))
                else:
                    lines.append('            reinterpret_cast<SubMerge_%X*>(%s)->sub_%016X(%s);' % (merge, ret, merge, arg))
            lines.append('        }')
        lines.append('    }')
    lines.append('    sub_0000000140A7CDE0(&this->internal_metadata, &from.internal_metadata);')
    lines.append('}')
    head = ['// Written by contrib/families/protobuf_mergefrom_message.py from the disassembly.', '']
    head.extend(fwd)
    if fwd:
        head.append('')
    head.extend(decls)
    if decls:
        head.append('')
    head.extend(gdecls)
    if gdecls:
        head.append('')
    head.extend(gdefs)
    if gdefs:
        head.append('')
    return prefix + '\n'.join(head + lines) + '\n'


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for e in functions():
            v = int(e[0], 16)
            if short(v) in busy:
                continue
            if e[1] != 469:
                continue
            if parse(img, v, e[1]):
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(e[1] for e in functions() if int(e[0], 16) == v)
        p = parse(img, v, ln)
        if not p:
            sys.exit('0x%X is not a handled protobuf MergeFrom shape' % v)
        out = gen(v, p)
        if out is None:
            sys.exit('0x%X shape cannot be generated' % v)
        print(out, end='')
    else:
        sys.exit(__doc__)
