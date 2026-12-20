# pbfields.py VA field...   field = kind:num:arg1[:arg2]   kinds: msg:N:MUT:RD  u32:N  bool:N  float:N  str:N:MUT
# hasbit for scalar fields = 1 << (index of the field). Members laid out from +0x18 in field order.
import sys, re, os, subprocess
import os as _os
HERE = _os.path.dirname(_os.path.abspath(__file__))
ROOT = _os.path.abspath(_os.path.join(HERE, '..', '..', '..'))
os.chdir(ROOT)
va = sys.argv[1]
specs = []
offs = {}
for a in sys.argv[2:]:
    off = None
    if '@' in a:
        a, off = a.split('@'); off = int(off, 16)
    sp = a.split(':'); specs.append(sp); offs[int(sp[1])] = off
import json as _json
_REG = _json.load(open('build/registry.json'))['functions']
def proto(x):
    e = _REG.get('0x0000000' + x)
    if e and e.get('text'):
        return e['text'].strip().rstrip(';')
    return proto_old(x)
def proto_old(x):
    for d in ('queue/matched', 'queue/submitted'):
        p = '%s/%s/candidate.cpp' % (d, x)
        if os.path.exists(p):
            m = re.search(r'^// 0x0*%s\s*\n([^\n{]*\([^\n{]*\))' % x, open(p).read(), re.M)
            if m: return m.group(1).strip()
    return ''
decls, members, cases = [], [], []
need = set()
for i, sp in enumerate(specs):
    kind, num = sp[0], int(sp[1])
    wt = {'pk': 2, 'rnmsg': 2, 'nmsg': 2, 'istr': 2, 'ibytes': 2, 'u64': 0, 'rmsg': 2, 'msg': 2, 'str': 2, 'u32': 0, 'bool': 0, 'float': 5, 'fx32': 5}[kind]
    tag = (num << 3) | wt
    sp.append(tag)
seen = set()
def NEXT(i):
    if i + 1 < len(specs):
        nt = specs[i+1][-1] if specs[i+1][-1] != 'self' else specs[i+1][-2]
        return '            if (ExpectTag(input, %d)) goto parse_f%d;\n' % (nt, int(specs[i+1][1]))
    return '            if (ExpectAtEnd(input)) goto success;\n'
for i, sp in enumerate(specs):
    kind, num, tag = sp[0], int(sp[1]), sp[-1]
    label = 'parse_f%d' % num
    if kind == 'pk':
        rep, pk = sp[2], sp[3]
        ft = 'RepeatedField_%s_%d' % (va, num)
        decls.append('struct %s\n{\n    void* pData;\n    int nSize;\n    int nCapacity;\n};' % ft)
        decls.append('bool sub_0000000%s(int nTagSize, uint32 nTag, CodedInput_14122C5C0* input, %s* pValues);   // 0x0000000%s' % (rep, ft, rep))
        decls.append('bool sub_0000000%s(CodedInput_14122C5C0* input, %s* pValues);   // 0x0000000%s' % (pk, ft, pk))
        members.append((offs.get(num), 0x10, '    %s tField%d;' % (ft, num)))
        cases.append('''        case %d:
        {
            if (tag == %d)
            {
            %s:
                DO_(sub_0000000%s(input, &tField%d));
            }
            else if (tag == %d)
            {
                DO_(sub_0000000%s(1, %d, input, &tField%d));
            }
            else
            {
                goto handle_unusual;
            }
%s            break;
        }
''' % (num, tag, label, pk, num, num << 3, rep, tag, num, NEXT(i)))
        continue
    if kind in ('nmsg', 'rnmsg'):
        mut, mg = sp[2], sp[3]
        pm = proto(mut)
        repeated = kind == 'rnmsg'
        mm = re.match(r'(\w+)\s*\*\s*(\w+)::(\w+)\(\s*\)', pm)
        m = re.match(r'(\w+)\s*\*\s*sub_0+%s\((\w+)\s*\*' % mut, pm)
        member = None
        if mm: ret_t, own_t, member = mm.group(1), mm.group(2), mm.group(3)
        else: ret_t, own_t = (m.group(1), m.group(2)) if m else ('Sub_%s_%d' % (va, num), 'Message_' + va)
        if repeated and not member and own_t == 'Message_' + va:
            own_t = 'Repeated_%s_%d' % (va, num)
        pmg = proto(mg)
        mmem = re.match(r'bool\s+(\w+)::MergePartialFromCodedStream\((.*?)\s*\*\s*\w*\)', pmg)
        m2 = re.search(r'sub_0+%s\(\s*(?:const\s+)?(\w+)\s*\*' % mg, pmg)
        mg_member = None
        if mmem:
            mg_t, mg_param = mmem.group(1), mmem.group(2).strip()
            mg_member = True
        else:
            mg_t = m2.group(1) if m2 else ret_t
        for t in (ret_t, mg_t):
            if t not in seen and t != 'Message_' + va: (decls.append('struct %s;' % t) if t not in ('void', 'char', 'int') else None); seen.add(t)
        if mut not in seen and member:
            decls.append('struct %s\n{\n    %s* %s();   // 0x0000000%s\n};' % (own_t, ret_t, member, mut)); seen.add(mut); seen.add(own_t)
        elif mut not in seen:
            if own_t not in seen and own_t != 'Message_' + va: decls.append('struct %s;' % own_t); seen.add(own_t)
            decls.append('%s* sub_0000000%s(%s* pThis);   // 0x0000000%s' % (ret_t, mut, own_t, mut)); seen.add(mut)
        if mg not in seen:
            if mg_member:
                if mg_param.startswith('::google') or mg_param.startswith(':: google'):
                    if 'gpns' not in seen:
                        decls.append('namespace google { namespace protobuf { namespace io { class CodedInputStream; } } }'); seen.add('gpns')
                    ptype = '::google::protobuf::io::CodedInputStream'
                else:
                    ptype = mg_param
                decls = [d for d in decls if d != 'struct %s;' % mg_t]
                decls.append('struct %s\n{\n    bool MergePartialFromCodedStream(%s* input);   // 0x0000000%s\n};' % (mg_t, ptype, mg)); seen.add(mg_t)
                callexpr = 'value->MergePartialFromCodedStream(reinterpret_cast<%s*>(input))' % ptype
            else:
                decls.append('bool sub_0000000%s(%s* pThis, CodedInput_14122C5C0* pInput);   // 0x0000000%s' % (mg, mg_t, mg))
                callexpr = 'sub_0000000%s(value, input)' % mg
            seen.add(mg)
            if 'clean32' not in seen:
                decls.append('''const uint8* sub_0000000140A6AFF0(const uint8* buffer, uint32* value);   // 0x0000000140A6AFF0
// iblis: differs ReadVarint32FromArray, declared here with the uint32 result it has in protobuf's source
static inline bool ReadVarint32SlowClean(CodedInputStream* input, uint32* value)
{
    unsigned long long result;
    if (!sub_0000000140A6B230(input, &result))
        return false;
    *value = (uint32)result;
    return true;
}
static inline bool ReadVarint32FallbackClean(CodedInputStream* input, uint32* value)
{
    if (BufferSize(input) >= 10 || (input->pEnd > input->pCur && !(input->pEnd[-1] & 0x80)))
    {
        const uint8* end = sub_0000000140A6AFF0(input->pCur, value);
        if (end == nullptr)
            return false;
        input->pCur = end;
        return true;
    }
    else
    {
        return ReadVarint32SlowClean(input, value);
    }
}
static inline bool ReadVarint32Clean(CodedInputStream* input, uint32* value)
{
    if (input->pCur < input->pEnd && *input->pCur < 0x80)
    {
        *value = *input->pCur;
        Advance(input, 1);
        return true;
    }
    else
    {
        return ReadVarint32FallbackClean(input, value);
    }
}'''); seen.add('clean32')
            decls.append('''static inline bool ReadMessage_%s(CodedInputStream* input, %s* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_0000000140A6AE90(input, length);
    if (!%s)
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}''' % (mg, mg_t, callexpr))
        if repeated:
            fld_t = own_t if (own_t != 'Message_' + va and not member) else 'Repeated_%s_%d' % (va, num)
            if member:
                arg = 'tField%d.%s()' % (num, member)
            else:
                arg = 'sub_0000000%s(&tField%d)' % (mut, num)
            if fld_t not in seen or ('struct %s;' % fld_t) in decls:
                decls = [d for d in decls if d != 'struct %s;' % fld_t]
                if not member:
                    decls.insert(1, 'struct %s\n{\n    void* aWords[3];\n};' % fld_t)
                seen.add(fld_t)
            members.append((offs.get(num), 0x18, '    %s tField%d;' % (own_t if member else fld_t, num)))
            sp.append('self')
        else:
            if member: arg = 'reinterpret_cast<%s*>(this)->%s()' % (own_t, member)
            else: arg = 'sub_0000000%s(reinterpret_cast<%s*>(this))' % (mut, own_t) if own_t != 'Message_' + va else 'sub_0000000%s(this)' % mut
            members.append((offs.get(num), 8, '    %s* pField%d;' % (ret_t, num)))
        if mg_t != ret_t: arg = 'reinterpret_cast<%s*>(%s)' % (mg_t, arg)
        stmt = 'DO_(ReadMessage_%s(input, %s));' % (mg, arg)
    elif kind == 'rmsg':
        add, rd = sp[2], sp[3]
        m = re.match(r'(\w+)\s*\*\s*sub_0+%s\((\w+)\s*\*' % add, proto(add))
        ret_t, fld_t = (m.group(1), m.group(2)) if m else ('Sub_%s_%d' % (va, num), 'Repeated_%s_%d' % (va, num))
        m2 = re.search(r'sub_0+%s\(\s*\w+\s*\*\s*\w+\s*,\s*(?:const\s+)?(\w+)\s*\*' % rd, proto(rd))
        rd_t = m2.group(1) if m2 else ret_t
        for t in (ret_t, rd_t):
            if t not in seen: (decls.append('struct %s;' % t) if t not in ('void', 'char', 'int') else None); seen.add(t)
        if fld_t not in seen:
            decls.append('struct %s\n{\n    void* aWords[3];\n};' % fld_t); seen.add(fld_t)
        if add not in seen:
            decls.append('%s* sub_0000000%s(%s* pField);   // 0x0000000%s' % (ret_t, add, fld_t, add)); seen.add(add)
        if rd not in seen:
            decls.append('bool sub_0000000%s(CodedInput_14122C5C0* input, %s* value);   // 0x0000000%s' % (rd, rd_t, rd)); seen.add(rd)
        arg = 'sub_0000000%s(&tField%d)' % (add, num)
        if rd_t != ret_t: arg = 'reinterpret_cast<%s*>(%s)' % (rd_t, arg)
        members.append((offs.get(num), 0x18, '    %s tField%d;' % (fld_t, num)))
        stmt = 'DO_(sub_0000000%s(input, %s));' % (rd, arg)
        sp.append('self')
    elif kind == 'msg':
        mut, rd = sp[2], sp[3]
        pm = proto(mut)
        mm = re.match(r'(\w+)\s*\*\s*(\w+)::(\w+)\(\s*\)', pm)
        m = re.match(r'(\w+)\s*\*\s*sub_0+%s\((\w+)\s*\*' % mut, pm)
        member = None
        if mm:
            ret_t, own_t, member = mm.group(1), mm.group(2), mm.group(3)
        else:
            ret_t, own_t = (m.group(1), m.group(2)) if m else ('Sub_%s_%d' % (va, num), 'Message_' + va)
        m2 = re.search(r'sub_0+%s\(\s*\w+\s*\*\s*\w+\s*,\s*(?:const\s+)?(\w+)\s*\*' % rd, proto(rd))
        rd_t = m2.group(1) if m2 else ret_t
        for t in (ret_t, own_t, rd_t):
            if t not in seen and t != 'Message_' + va:
                (decls.append('struct %s;' % t) if t not in ('void', 'char', 'int') else None); seen.add(t)
        if mut not in seen and member:
            decls = [d for d in decls if d != 'struct %s;' % own_t]
            decls.append('struct %s\n{\n    %s* %s();   // 0x0000000%s\n};' % (own_t, ret_t, member, mut)); seen.add(mut)
        elif mut not in seen:
            decls.append('%s* sub_0000000%s(%s* pThis);   // 0x0000000%s' % (ret_t, mut, own_t, mut)); seen.add(mut)
        if rd not in seen:
            decls.append('bool sub_0000000%s(CodedInput_14122C5C0* input, %s* value);   // 0x0000000%s' % (rd, rd_t, rd)); seen.add(rd)
        if member:
            arg = 'reinterpret_cast<%s*>(this)->%s()' % (own_t, member)
        else:
            arg = 'sub_0000000%s(reinterpret_cast<%s*>(this))' % (mut, own_t) if own_t != 'Message_' + va else 'sub_0000000%s(this)' % mut
        if rd_t != ret_t: arg = 'reinterpret_cast<%s*>(%s)' % (rd_t, arg)
        members.append((offs.get(num), 8, '    %s* pField%d;' % (ret_t, num)))
        stmt = 'DO_(sub_0000000%s(input, %s));' % (rd, arg)
    elif kind == 'u32':
        need.add('u32'); members.append((offs.get(num), 4, '    uint32 nField%d;' % num))
        stmt = 'DO_(sub_0000000140711F50(input, &nField%d));\n                aHasBits[0] |= 0x%08Xu;' % (num, 1 << i)
    elif kind == 'bool':
        need.add('bool'); members.append((offs.get(num), 1, '    bool bField%d;' % num))
        stmt = 'DO_(ReadBool(input, &bField%d));\n                aHasBits[0] |= 0x%08Xu;' % (num, 1 << i)
    elif kind in ('istr', 'ibytes'):
        if 'NewString' not in seen:
            decls.append(open(os.path.join(HERE, 'newstring.txt')).read()); seen.add('NewString')
        if kind == 'istr' and 'verify' not in seen:
            decls.append('bool sub_0000000140A7CB80(CodedInput_14122C5C0* pInput, ProtoString_1413B9650* pValue);   // 0x0000000140A7CB80\nbool sub_0000000140A93B50(const char* pData, int nSize);   // 0x0000000140A93B50'); seen.add('verify')
        if kind == 'ibytes' and 'bytes' not in seen:
            decls.append('bool sub_0000000140A7CC30(CodedInput_14122C5C0* pInput, ProtoString_1413B9650* pValue);   // 0x0000000140A7CC30'); seen.add('bytes')
        bit = int(sp[2], 16) if len(sp) > 3 and sp[2] else (1 << i)
        members.append((offs.get(num), 8, '    ProtoString_1413B9650* pField%d;' % num))
        stmt = 'aHasBits[0] |= 0x%08Xu;\n                if (pField%d == g_0000000141DEAF58)\n                    pField%d = NewString();\n                ' % (bit, num, num)
        if kind == 'istr':
            stmt += 'DO_(sub_0000000140A7CB80(input, pField%d));\n                DO_(sub_0000000140A93B50(pField%d->pData, static_cast<int>(pField%d->nSize)));' % (num, num, num)
        else:
            stmt += 'DO_(sub_0000000140A7CC30(input, pField%d));' % num
    elif kind == 'u64':
        members.append((offs.get(num), 8, '    unsigned long long nField%d;' % num))
        stmt = 'DO_(ReadVarint64(input, &nField%d));\n                aHasBits[0] |= 0x%08Xu;' % (num, 1 << i)
    elif kind == 'str':
        mut = sp[2]
        if 'ProtoString' not in seen:
            decls.append('struct ProtoString_1413B9650\n{\n    char* pData;\n    unsigned long long nSize;\n};\nbool sub_0000000140A7CB80(CodedInput_14122C5C0* pInput, ProtoString_1413B9650* pValue);   // 0x0000000140A7CB80\nbool sub_0000000140A93B50(const char* pData, int nSize);   // 0x0000000140A93B50'); seen.add('ProtoString')
        if mut not in seen:
            decls.append('ProtoString_1413B9650* sub_0000000%s(Message_%s* pThis);   // 0x0000000%s' % (mut, va, mut)); seen.add(mut)
        members.append((offs.get(num), 8, '    ProtoString_1413B9650* pField%d;' % num))
        stmt = 'DO_(sub_0000000140A7CB80(input, sub_0000000%s(this)));\n                DO_(sub_0000000140A93B50(pField%d->pData, static_cast<int>(pField%d->nSize)));' % (mut, num, num)
    elif kind == 'fx32':
        need.add('fx32'); members.append((offs.get(num), 4, '    uint32 nField%d;' % num))
        stmt = 'DO_(sub_0000000140753F60(reinterpret_cast<Stream_140753F60*>(input), &nField%d));\n                aHasBits[0] |= 0x%08Xu;' % (num, 1 << i)
    elif kind == 'float':
        need.add('float'); members.append((offs.get(num), 4, '    float fField%d;' % num))
        stmt = 'DO_(ReadFloat(input, &fField%d));\n                aHasBits[0] |= 0x%08Xu;' % (num, 1 << i)
    rep = sp[-1] == 'self'
    lab = ('            %s:\n' % label) if (i > 0 or rep) else ''
    nxt = (('            if (ExpectTag(input, %d)) goto %s;\n' % (tag, label)) if rep else '') + ((('            if (ExpectTag(input, %d)) goto parse_f%d;\n' % (specs[i+1][-1] if specs[i+1][-1] != 'self' else specs[i+1][-2], int(specs[i+1][1]))) if i + 1 < len(specs) else '            if (ExpectAtEnd(input)) goto success;\n'))
    cases.append('''        case %d:
        {
            if (tag == %d)
            {
%s                %s
            }
            else
            {
                goto handle_unusual;
            }
%s            break;
        }
''' % (num, tag, lab, stmt, nxt))
if 'u32' in need: decls.insert(0, 'bool sub_0000000140711F50(CodedInput_14122C5C0* input, uint32* value);   // 0x0000000140711F50')
if 'bool' in need: decls.append('static inline bool ReadBool(CodedInputStream* input, bool* value)\n{\n    unsigned long long temp;\n    if (!ReadVarint64(input, &temp))\n        return false;\n    *value = temp != 0;\n    return true;\n}')
if 'fx32' in need or 'float' in need: decls.append('''struct Stream_140753F60;
bool sub_0000000140753F60(Stream_140753F60* pThis, unsigned int* pOut);   // 0x0000000140753F60''')
if 'float' in need: decls.append('''static inline float DecodeFloat(uint32 value)
{
    union { float f; uint32 i; };
    i = value;
    return f;
}
static inline bool ReadFloat(CodedInputStream* input, float* value)
{
    uint32 temp;
    if (!sub_0000000140753F60(reinterpret_cast<Stream_140753F60*>(input), &temp))
        return false;
    *value = DecodeFloat(temp);
    return true;
}''')
decls.insert(0, 'struct Message_%s;' % va)
open('/tmp/d.txt', 'w').write('\n'.join(decls) + '\n')
if all(o is None for o, _, _ in members):
    mtxt = '\n'.join(m for _, _, m in members) + '\n'
else:
    # place members with known offsets; unknown ones (pointers) fill 8-aligned gaps in order
    taken = {}
    for o, sz, m in members:
        if o is not None: taken[o] = (sz, m)
    cur = 0x18
    for o, sz, m in members:
        if o is None:
            while any(k <= cur < k + taken[k][0] or cur <= k < cur + 8 for k in taken): cur += 8
            taken[cur] = (sz, m); cur += 8
    mtxt = ''; pos = 0x18
    for k in sorted(taken):
        if k > pos: mtxt += '    char _pad%X[0x%X];\n' % (pos, k - pos)
        mtxt += taken[k][1] + '   // 0x%X\n' % k; pos = k + taken[k][0]
open('/tmp/m.txt', 'w').write(mtxt)
open('/tmp/c.txt', 'w').write(''.join(cases))
head = open(ROOT + '/work/%s/BRIEF.md' % va).read().split('## Disassembly')[1].split('cmp eax, 0x7f')[0]
env0 = dict(os.environ)
if '0x140a6ae90' not in head: env0['PBMODE'] = 'merge'
subprocess.run(['python3', os.path.join(HERE, 'pbgen.py'), va, '/tmp/d.txt', '/tmp/m.txt', '/tmp/c.txt'], env=env0)
env = {k: v for k, v in os.environ.items() if k != 'TMPDIR'}
r = subprocess.run(['python3', 'tools/match.py', '0x' + va, '--scratch'], capture_output=True, text=True, env=env)
print(va, '\n'.join(l for l in r.stdout.splitlines() if not l.startswith('  bodies') and 'scratch' not in l)[:1200])
