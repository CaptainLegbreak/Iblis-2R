# pbauto.py VA -> pbfields spec from the brief's disassembly (per-tag block analysis), or SKIP <reason>
import sys, re
import os as _os
HERE = _os.path.dirname(_os.path.abspath(__file__))
ROOT = _os.path.abspath(_os.path.join(HERE, '..', '..', '..'))
va = sys.argv[1].upper().replace('0X', '').lstrip('0')
lines = open(ROOT + '/work/%s/BRIEF.md' % va).read().split('## Disassembly')[1].split('## References')[0].splitlines()
ins = []
for l in lines:
    m = re.match(r'([0-9A-F]{16})\s+(.*?)\s*(;.*)?$', l)
    if m: ins.append((int(m.group(1), 16), m.group(2).strip()))
addr = {a: k for k, (a, i) in enumerate(ins)}
SKIP = {'0x140a6aff0', '0x140a6b230', '0x140a6ae90', '0x140a6b080', '0x140a6c870'}
tags = {}
for k, (a, i) in enumerate(ins):
    m = re.match(r'cmp edx, (0x[0-9a-f]+|\d+)$', i)
    if m:
        t = int(m.group(1), 0)
        if t >= 8 and (t & 7) in (0, 2, 5) and k + 1 < len(ins):
            j = ins[k + 1][1]
            if j.startswith('jne'): tags[t] = k + 2
            elif j.startswith('je '):
                tgt = int(j.split()[1], 16)
                if tgt in addr: tags[t] = addr[tgt]
if not tags: print('SKIP no tags'); sys.exit()
spec = []
def call(i):
    m = re.match(r'call (0x[0-9a-f]+)$', i); return m.group(1) if m else None
packed = {t >> 3 for t in tags if (t & 7) == 0 and (t | 2) in tags}
for t in sorted(tags):
    num, wt = t >> 3, t & 7
    if num in packed:
        if wt == 2: continue
        bu = ins[tags[t]:tags[t] + 12]; bp = ins[tags[t | 2]:tags[t | 2] + 12]
        cu = [call(i) for a, i in bu if call(i) and call(i) not in SKIP]
        cp = [call(i) for a, i in bp if call(i) and call(i) not in SKIP]
        off = [re.match(r'lea r9, \[r\w+ \+ (0x[0-9a-f]+)\]', i) for a, i in bu]
        off = [o.group(1) for o in off if o]
        if not cu or not cp or not off: print('SKIP packed field %d shape' % num); sys.exit()
        spec.append('pk:%d:%s:%s@%s' % (num, cu[0][2:].upper().zfill(9), cp[0][2:].upper().zfill(9), off[0][2:]))
        continue
    b = tags[t]; blk = ins[b:b + 45]
    calls = [(k, call(i)) for k, (a, i) in enumerate(blk) if call(i) and call(i) not in SKIP]
    if wt == 2 and len(calls) < 2:
        blk = ins[b:b + 90]
        calls = [(k, call(i)) for k, (a, i) in enumerate(blk) if call(i) and call(i) not in SKIP]
    hx = lambda c: c[2:].upper().zfill(9)
    if wt == 2 and re.match(r'or dword ptr \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ 0x10\], ', blk[0][1]) and 'g_0000000141DEAF58' in open(ROOT + '/work/%s/BRIEF.md' % va).read():
        bm = re.match(r'or dword ptr \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ 0x10\], (0x[0-9a-f]+|\d+)$', blk[0][1])
        bit = '%x' % int(bm.group(1), 0) if bm else ''
        om = re.match(r'mov rdx, qword ptr \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ (0x[0-9a-f]+)\]', blk[1][1])
        cs = [c for k, c in calls]
        if '0x140a7cb80' in cs and '0x140a93b50' in cs: kind = 'istr'
        elif '0x140a7cc30' in cs: kind = 'ibytes'
        else: print('SKIP tag %d inline string reader unknown' % t); sys.exit()
        spec.append('%s:%d:%s' % (kind, num, bit) + ('@' + om.group(1)[2:] if om else '')); continue
    if wt == 2:
        if len(calls) < 2: print('SKIP tag %d: no mutable/read pair' % t); sys.exit()
        (k1, mut), (k2, rd) = calls[0], calls[1]
        between = [i for a, i in blk[k1 + 1:k2]]
        if any('0x140a6ae90' in i for i in between):
            rep = re.match(r'lea rcx, \[r\w+ \+ (0x[0-9a-f]+)\]', blk[k1 - 1][1]) if k1 else None
            if rep: spec.append('rnmsg:%d:%s:%s@%s' % (num, hx(mut), hx(rd), rep.group(1)[2:]))
            else: spec.append('nmsg:%d:%s:%s' % (num, hx(mut), hx(rd)))
            continue
        if rd == '0x140a7cb80':
            if len(calls) < 3 or calls[2][1] != '0x140a93b50': print('SKIP string without verify'); sys.exit()
            k3 = calls[2][0]
            off = [re.match(r'mov rcx, qword ptr \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ (0x[0-9a-f]+)\]', blk[j][1]) for j in range(k3 - 4, k3)]
            off = [o.group(1) for o in off if o]
            spec.append('str:%d:%s' % (num, hx(mut)) + ('@' + off[0][2:] if off else ''))
        else:
            rep = re.match(r'lea rcx, \[r\w+ \+ (0x[0-9a-f]+)\]', blk[k1 - 1][1]) if k1 else None
            if rep: spec.append('rmsg:%d:%s:%s@%s' % (num, hx(mut), hx(rd), rep.group(1)[2:]))
            else: spec.append('msg:%d:%s:%s' % (num, hx(mut), hx(rd)))
    elif wt == 5:
        if not calls or calls[0][1] != '0x140753f60': print('SKIP wt5 without fixed32 reader'); sys.exit()
        k = calls[0][0]
        d = [re.match(r'lea rdx, \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ (0x[0-9a-f]+)\]', blk[j][1]) for j in range(max(0, k - 3), k)]
        d = [o.group(1) for o in d if o]
        if d: spec.append('fx32:%d@%s' % (num, d[-1][2:]))
        else:
            off = [re.match(r'movss dword ptr \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ (0x[0-9a-f]+)\], xmm0', blk[j][1]) for j in range(k, min(len(blk), k + 8))]
            off = [o.group(1) for o in off if o]
            spec.append('float:%d' % num + ('@' + off[0][2:] if off else ''))
    else:
        first = None
        for k, (a, i) in enumerate(blk[:25]):
            c = call(i)
            if c == '0x140711f50': first = ('u32', k); break
            if i.startswith('setne'): first = ('bool', k); break
            if re.match(r'lea rdx, \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ 0x[0-9a-f]+\]$', i) and any(x.startswith('cmp rax, qword ptr [rbx + 0x10]') for _, x in blk[k-1:k+2]): first = ('u64', k); break
            if c and c not in SKIP: break
        if not first: print('SKIP tag %d varint kind unknown' % t); sys.exit()
        kind, k = first
        if kind == 'u32':
            d = [re.match(r'lea rdx, \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ (0x[0-9a-f]+)\]', blk[j][1]) for j in range(max(0, k - 3), k)]
            d = [o.group(1) for o in d if o]
            spec.append('u32:%d' % num + ('@' + d[-1][2:] if d else ''))
        elif kind == 'bool':
            off = [re.match(r'mov byte ptr \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ (0x[0-9a-f]+)\], al', i) for a, i in blk[k:k + 6]]
            off = [o.group(1) for o in off if o]
            spec.append('bool:%d' % num + ('@' + off[0][2:] if off else ''))
        else:
            o = re.match(r'lea rdx, \[(?:rdi|rsi|rbp|r12|r13|r14|r15) \+ (0x[0-9a-f]+)\]', blk[k][1]).group(1)
            spec.append('u64:%d@%s' % (num, o[2:]))
print(' '.join(spec))
