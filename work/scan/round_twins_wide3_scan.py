"""Wider twin scan pass 3 (round_twins_wide3).

Scans unmatched functions in build/functions.json / build/registry.json (not in
queue/matched, attempted, submitted, claimed or untried) for twin pairs.

Changes from round_twins_wide2:
  * wider size window: byte gaps of 16+ are allowed (up to max(128, 50% of the
    larger function));
  * token edit distance <= 5, ratio >= 0.80, token length difference <= 12;
  * an extra pair rule: two functions that share the same direct callee set and
    the same constant pool are paired even when their token shapes differ more;
  * known dead sets, middleware shapes and library modules are excluded from
    targets and groups whose members are all middleware are tagged middleware.

Writes work/scan/round_twins_wide3.json with groups sorted smallest first.

  python work/scan/round_twins_wide3_scan.py
"""
import collections
import csv
import difflib
import json
import os
import re
import subprocess
import sys
import time

sys.path.insert(0, 'tools')
import common  # noqa: E402
import capstone  # noqa: E402

CHAT = '2r-twin2'
OUT = 'work/scan/round_twins_wide3.json'
MIN_SIZE, MAX_SIZE = 16, 2000
MIN_TOKENS = 5
MAX_TOKEN_DIFF = 5
MIN_RATIO = 0.80
MAX_TOKEN_LEN_DIFF = 12
CALLEE_RATIO_MIN = 0.40

DO_NOT_TOUCH = {
    # object factories
    '14075DD10', '14117AA50', '14117EC10', '14118AC60', '141236C40', '1412BE990', '141179DC0',
    # five protobuf repeated-string load-order cases
    '1412167E0', '141293970', '1411B35F0', '140745690', '1412B3660',
    # close-miss set
    '1408C9850', '1412A1230', '140257040', '1400644A0', '140CB9170', '140180650', '140B6DC70', '140425650',
    '1415AAAD0', '140BC72B0',
    '1413727B0', '1415DBC40', '1415DBD40',
    # group 0x1415303E0 and old exclusions
    '1415303E0', '1413F3A10', '141405640',
    # 11 two-string arena cases
    '1413D2FB0', '1413DED70', '1413FA8D0', '1413FADB0', '141407600', '1414108A0',
    '141411040', '1414118C0', '141421100', '141421A60', '141519AB0',
    # old arena-family exclusions
    '141547104', '141547158', '1415471DC', '141547260', '14154729C', '14156FA78', '14156FAB4',
}

LIB_MODULES = {'FMOD', 'MSVC runtime', 'Botan', 'ICU', 'protobuf', 'libvpx', 'bgs-sdk', 'Granny', 'NVIDIA NGX'}

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
img = common.Image(common.settings()['image'])
ROOT = common.ROOT

fn_raw = json.load(open(os.path.join(ROOT, 'build', 'functions.json')))['functions']
STATE = {common.va_key(e[0]): e[2] for e in fn_raw}
SIZE = {common.va_key(e[0]): e[1] for e in fn_raw}
NAME = {common.va_key(e[0]): (e[3] if len(e) > 3 and e[3] != 'leaf' else None) for e in fn_raw}
ORDER = [common.va_key(e[0]) for e in fn_raw]
MODULE = {}
try:
    for r in csv.DictReader(open(os.path.join(ROOT, 'names.csv'), encoding='utf-8', errors='replace')):
        try:
            a = common.va_key(r['address'])
        except Exception:
            continue
        if r.get('module'):
            MODULE[a] = r['module']
except Exception:
    pass
IMPORTS = {}
try:
    ij = json.load(open(os.path.join(ROOT, 'build', 'imports.json')))
    for k, v in ij.get('named', {}).items():
        IMPORTS[k.upper()] = v
    for s in ij.get('slots', []):
        IMPORTS.setdefault(s.upper(), '?')
except Exception:
    pass


def key(va):
    return str(va).upper().replace('0X', '').lstrip('0')


def norm_key(va):
    return common.va_key(va)[-9:]


def queue_sets():
    out = {}
    for name in ('matched', 'attempted', 'submitted', 'claimed', 'untried'):
        d = os.path.join(ROOT, 'queue', name)
        names = os.listdir(d) if os.path.isdir(d) else []
        if name in ('claimed', 'untried'):
            names = [x[:-5] if x.endswith('.json') else x for x in names]
        out[name] = set(x.upper() for x in names)
    return out


def read_functions():
    r = subprocess.run(['git', '-C', ROOT, 'show', 'origin/main:build/functions.json'],
                       capture_output=True, text=True)
    if r.returncode == 0 and r.stdout:
        return json.loads(r.stdout)['functions']
    return fn_raw


def reg_class(name):
    if name.startswith('xmm'):
        return 'XMM'
    if name.startswith('ymm'):
        return 'YMM'
    if name == 'rip':
        return 'RIP'
    if name in ('rsp', 'rbp'):
        return 'STK'
    if name in ('r8', 'r9', 'r10', 'r11'):
        return 'R8'
    return 'GPR'


def decode(va, size):
    try:
        data = img.read(int(va, 16) - common.BASE, size)
        ins = list(md.disasm(data, int(va, 16)))
    except Exception:
        return None
    if not ins:
        return None
    return ins


def tokens(ins):
    out = []
    for i in ins:
        ops = []
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_REG:
                ops.append(reg_class(i.reg_name(op.reg)))
            elif op.type == capstone.x86.X86_OP_IMM:
                ops.append('I')
            elif op.type == capstone.x86.X86_OP_MEM:
                m = op.mem
                base = '' if not m.base else reg_class(i.reg_name(m.base))
                idx = '' if not m.index else reg_class(i.reg_name(m.index))
                ops.append('M%s%s+d' % (base, ('+' + idx + '*' + str(m.scale)) if idx else ''))
            else:
                ops.append('?')
        out.append(i.mnemonic + ' ' + ' '.join(ops))
    return out


def signature(ins, va, size):
    """direct callee set + constant pool (immediates and rip data refs)."""
    lo, hi = int(va, 16), int(va, 16) + size
    callees = set()
    consts = collections.Counter()
    shapes = []
    for i in ins:
        mn = i.mnemonic
        is_branch = mn.startswith('j') or mn in ('call', 'loop', 'loope', 'loopne')
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_IMM:
                v = op.imm & 0xffffffffffffffff
                if (mn.startswith('call') or mn.startswith('j')) and lo <= v < hi:
                    continue
                if mn.startswith('call'):
                    callees.add(v)
                    continue
                if mn.startswith('j'):
                    continue
                consts[str(v)] += 1
            elif op.type == capstone.x86.X86_OP_MEM and op.mem.base:
                try:
                    base = i.reg_name(op.mem.base)
                except Exception:
                    base = ''
                if base == 'rip' and not is_branch:
                    tgt = (i.address + i.size + op.mem.disp) & 0xffffffffffffffff
                    consts['R'+str(tgt)] += 1
                elif base in ('gs', 'fs'):
                    shapes.append('TLS')
        if mn.startswith('call') and any(op.type == capstone.x86.X86_OP_MEM and op.mem.base and
                                        i.reg_name(op.mem.base) == 'rip' for op in i.operands):
            for op in i.operands:
                if op.type == capstone.x86.X86_OP_MEM and op.mem.base and i.reg_name(op.mem.base) == 'rip':
                    tgt = (i.address + i.size + op.mem.disp) & 0xffffffffffffffff
                    callees.add(('IAT', tgt))
    return frozenset(callees), tuple(sorted(consts.items())), shapes


def trigrams(seq, n=3):
    return [tuple(seq[k:k + n]) for k in range(max(0, len(seq) - n + 1))]


def edit_changes(a, b):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    changes = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != 'equal':
            changes += max(i2 - i1, j2 - j1)
    return changes, sm.ratio()


def byte_middleware(ins, va, size):
    """Shape signals from work/scan/middleware_shapes.md.  Returns reason or None."""
    txt = [(i.mnemonic, i.op_str) for i in ins]
    mns = [m for m, _ in txt]
    ops = ' ; '.join('%s %s' % t for t in txt)
    # FMOD null-object getter/setter stub: test rcx,rcx; lea rax,[rcx+off]; mov edx,const; cmove rax,rdx
    if 'cmove' in mns and ('test rcx, rcx' in ops) and re.search(r'lea rax, \[rcx', ops):
        return 'FMOD object getter/setter stub'
    # FMOD field logger wrapper: test edx,edx; jne; cmove ... movss ... cvtps2pd ... call
    if 'cmove' in mns and 'cvtps2pd' in mns and ('test edx, edx' in ops or 'movss' in mns):
        return 'FMOD field logger wrapper'
    # platform import wrapper: tiny function whose only call goes through an import slot
    non_nop = [m for m in mns if m not in ('nop', 'int3', 'ret', 'jmp')]
    if size <= 40 and any(m == 'call' for m in mns) and 'call qword ptr [rip' in ops:
        return 'platform import wrapper'
    # UCRT/vcruntime guard-dispatch thunk: lea r8/r9/rdx rip args + small ecx + call try_get_function
    if ops.count('lea r8, [rip') + ops.count('lea r9, [rip') + ops.count('lea rdx, [rip') >= 2 \
            and ('mov ecx,' in ops or 'mov ecx, ' in ops):
        return 'UCRT/vcruntime guard-dispatch thunk'
    # guarded static init with a TLS guard
    if 'TLS' in [x for x in []] or ('gs:' in ops or re.search(r'\[.*tls', ops)):
        return 'guarded static init with TLS guard'
    return None


def main():
    qs = queue_sets()
    excluded = qs['matched'] | qs['attempted'] | qs['submitted'] | qs['claimed'] | qs['untried']
    skip = set(DO_NOT_TOUCH)
    sl = os.path.join(ROOT, 'tools', 'skip_list.txt')
    if os.path.exists(sl):
        for line in open(sl):
            line = line.strip()
            if line and not line.startswith('#'):
                skip.add(key(line.split()[0]))
    notes_p = os.path.join(ROOT, 'work', 'scan', 'never_attempted_notes.md')
    if os.path.exists(notes_p):
        for m in re.findall(r'0x[0-9A-Fa-f]+', open(notes_p).read()):
            skip.add(key(m))

    fns = read_functions()
    rows = []
    for e in fns:
        va, size, state = e[0], e[1], e[2]
        k = key(va)
        if state in ('missing', 'protected', 'stub'):
            continue
        if k in excluded or k in skip:
            continue
        if k.startswith('1409') or k.startswith('14086'):
            continue
        if not (MIN_SIZE <= size <= MAX_SIZE):
            continue
        rows.append((va, size, state, e[3] if len(e) > 3 and e[3] != 'leaf' else None))

    print('eligible unmatched candidates: %d' % len(rows), flush=True)
    fns_by_va = {va: size for va, size, state, name in rows}
    names_by_va = {va: name for va, size, state, name in rows}
    state_by_va = {va: state for va, size, state, name in rows}
    t0 = time.time()
    seqs = {}
    mnem = {}
    sigs = {}
    for va, size, state, name in rows:
        ins = decode(va, size)
        if not ins:
            continue
        seq = tokens(ins)
        if len(seq) < MIN_TOKENS:
            continue
        seqs[va] = seq
        mnem[va] = [x.split(' ', 1)[0] for x in seq]
        sigs[va] = signature(ins, va, size)
    print('tokenized: %d in %.1fs' % (len(seqs), time.time() - t0), flush=True)

    inv = collections.defaultdict(list)
    for va, seq in seqs.items():
        for tg in set(trigrams(seq)):
            inv[tg].append(va)
    print('indexed %d trigrams in %.1fs' % (len(inv), time.time() - t0), flush=True)

    vas = list(seqs)
    pos = {va: i for i, va in enumerate(vas)}
    sizes = {va: fns_by_va[va] for va in vas}
    pair_kind = {}
    pairs = []

    def addpair(a, b, kind, changes=0, ratio=1.0):
        if a == b:
            return
        kk = (a, b) if pos[a] < pos[b] else (b, a)
        if kk not in pair_kind:
            pair_kind[kk] = [kind, changes, ratio]
        else:
            pair_kind[kk][0] = pair_kind[kk][0] + '+' + kind if kind not in pair_kind[kk][0] else pair_kind[kk][0]

    for idx, va in enumerate(vas):
        seq = seqs[va]
        sz = sizes[va]
        tgs = set(trigrams(seq))
        if not tgs:
            continue
        counts = collections.Counter()
        for tg in tgs:
            for ova in inv.get(tg, ()):
                if pos[ova] <= idx:
                    continue
                osz = sizes[ova]
                if osz == sz:
                    continue
                if abs(osz - sz) > max(128, int(0.5 * max(osz, sz))):
                    continue
                counts[ova] += 1
        if not counts:
            continue
        for ova, shared in counts.most_common(60):
            oseq = seqs[ova]
            if abs(len(oseq) - len(seq)) > MAX_TOKEN_LEN_DIFF:
                continue
            changes, ratio = edit_changes(seq, oseq)
            if changes <= MAX_TOKEN_DIFF and ratio >= MIN_RATIO:
                addpair(va, ova, 'shape', changes, ratio)
        if (idx + 1) % 2000 == 0:
            print('scanned %d/%d, pairs %d, %.1fs' % (idx + 1, len(vas), len(pair_kind), time.time() - t0), flush=True)

    # Rule 2: same direct callee set + same constant pool even with a bigger length difference.
    by_cal = collections.defaultdict(list)
    by_cal_cst = collections.defaultdict(list)
    for va in vas:
        cal, cst, _ = sigs[va]
        if not cal:
            continue
        by_cal[cal].append(va)
        if cst:
            by_cal_cst[(cal, cst)].append(va)
    n_cal = 0
    for cal, group in by_cal_cst.items():
        if len(group) < 2 or len(group) > 40:
            continue
        for i in range(len(group)):
            for j in range(i + 1, len(group)):
                a, b = group[i], group[j]
                if sizes[a] == sizes[b]:
                    continue
                if abs(sizes[a] - sizes[b]) < 16:
                    continue
                seq_a, seq_b = seqs[a], seqs[b]
                if abs(len(seq_a) - len(seq_b)) > max(20, int(0.75 * max(len(seq_a), len(seq_b)))):
                    continue
                changes, ratio = edit_changes(seq_a, seq_b)
                if ratio < CALLEE_RATIO_MIN:
                    continue
                addpair(a, b, 'callee', changes, ratio)
                n_cal += 1
    print('callee+constant pairs: %d, total pairs %d in %.1fs' % (n_cal, len(pair_kind), time.time() - t0), flush=True)

    for (a, b), (kind, changes, ratio) in pair_kind.items():
        pairs.append((a, b, kind, changes, ratio, sizes[b] - sizes[a]))

    parent = {va: va for va in vas}

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    def union(a, b):
        ra, rb = find(a), find(b)
        if ra != rb:
            parent[rb] = ra

    for a, b, kind, changes, ratio, gap in pairs:
        union(a, b)
    comps = collections.defaultdict(list)
    for va in vas:
        comps[find(va)].append(va)
    pair_map = collections.defaultdict(list)
    for a, b, kind, changes, ratio, gap in pairs:
        pair_map[find(a)].append((a, b, kind, changes, ratio, gap))

    groups = []
    for root, members in comps.items():
        if len(members) < 2:
            continue
        plist = pair_map.get(root, [])
        if not plist:
            continue
        members = sorted(members, key=lambda v: (sizes[v], int(v, 16)))
        mn_seqs = [mnem[v] for v in members]
        prefix = []
        for bits in zip(*mn_seqs):
            if len(set(bits)) == 1:
                prefix.append(bits[0])
            else:
                break
        label = '_'.join(prefix[:4]) or '_'.join(mn_seqs[0][:3])
        label = re.sub(r'[^A-Za-z0-9_]+', '_', label).strip('_') or 'shape'
        lead = min(plist, key=lambda p: (p[3], -p[4], abs(p[5])))
        kinds = collections.Counter(p[2] for p in plist)
        groups.append({
            'name': '',
            'min_size': min(sizes[v] for v in members),
            'max_size': max(sizes[v] for v in members),
            'count': len(members),
            'pair_count': len(plist),
            'pair_kinds': dict(kinds),
            'label': label,
            'members': [{'va': v, 'size': sizes[v], 'tokens': len(seqs[v]),
                         'name': names_by_va.get(v),
                         'module': MODULE.get(v)} for v in members],
            'lead_pair': {'a': lead[0], 'b': lead[1], 'size_a': sizes[lead[0]], 'size_b': sizes[lead[1]],
                          'token_diff': lead[3], 'ratio': round(lead[4], 4), 'size_gap': lead[5],
                          'kind': lead[2]},
        })

    groups.sort(key=lambda g: (g['min_size'], g['max_size'], -len(g['members']), g['lead_pair']['a']))

    # Tag each group target or middleware.
    for gi, g in enumerate(groups, 1):
        g['name'] = 'g%03d_%s' % (gi, g['label'])
        g.pop('label', None)
        mw_members = 0
        mods = collections.Counter()
        reasons = []
        for m in g['members']:
            va = m['va']
            mod = MODULE.get(va)
            reason = None
            if STATE.get(va) == 'middleware':
                reason = 'state middleware'
            elif mod in LIB_MODULES:
                reason = 'library module ' + mod
            else:
                ins = decode(va, sizes[va])
                if ins:
                    bm = byte_middleware(ins, va, sizes[va])
                    if bm:
                        reason = bm
            if reason:
                mw_members += 1
                if mod:
                    mods[mod] += 1
                if reason not in reasons:
                    reasons.append(reason)
        g['middleware_members'] = mw_members
        g['library_modules'] = sorted(mods)
        if mw_members == len(g['members']):
            g['class'] = 'middleware'
            parts = []
            if 'state middleware' in reasons:
                parts.append('all members state middleware')
            else:
                parts.append('all members match middleware shape: ' + ', '.join(reasons[:3]))
            if mods:
                parts.append('modules: ' + ', '.join('%s=%d' % (k, v) for k, v in sorted(mods.items())))
            g['class_reason'] = '; '.join(parts)
        elif mw_members:
            g['class'] = 'target'
            g['class_reason'] = '%d/%d members middleware (%s); %d game target(s)' % (
                mw_members, len(g['members']), ', '.join(reasons[:2]), len(g['members']) - mw_members)
        else:
            g['class'] = 'target'
            g['class_reason'] = 'no member is middleware; no library shape signals'

    doc = {
        'chat': CHAT,
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'method': 'unmatched-vs-unmatched twin pass 3: normalized opcode token shape (size window gap 16+, token edit distance <= %d, ratio >= %.2f, token length diff <= %d) OR same direct callee set + constant pool (ratio >= %.2f), grouped by connected component, tagged target/middleware' % (MAX_TOKEN_DIFF, MIN_RATIO, MAX_TOKEN_LEN_DIFF, CALLEE_RATIO_MIN),
        'origin_main': subprocess.run(['git', '-C', ROOT, 'rev-parse', 'origin/main'], capture_output=True, text=True).stdout.strip(),
        'candidate_count': len(rows),
        'tokenized_count': len(seqs),
        'pair_count': len(pairs),
        'group_count': len(groups),
        'target_group_count': sum(1 for g in groups if g['class'] == 'target'),
        'middleware_group_count': sum(1 for g in groups if g['class'] == 'middleware'),
        'groups': groups,
    }
    os.makedirs(os.path.dirname(os.path.join(ROOT, OUT)), exist_ok=True)
    json.dump(doc, open(os.path.join(ROOT, OUT), 'w'), indent=1)
    print('wrote %d groups (%d pairs, %d target, %d middleware) to %s' % (
        len(groups), len(pairs), doc['target_group_count'], doc['middleware_group_count'], OUT), flush=True)
    for g in groups[:60]:
        print('%s %s count %d sizes %d-%d lead %s/%s diff %d ratio %.2f gap %d' % (
            g['name'], g['class'], g['count'], g['min_size'], g['max_size'],
            g['lead_pair']['a'], g['lead_pair']['b'], g['lead_pair']['token_diff'],
            g['lead_pair']['ratio'], g['lead_pair']['size_gap']))


if __name__ == '__main__':
    sys.exit(main())
