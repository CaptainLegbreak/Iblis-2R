"""Wider twin scan pass 4 (round_twins_wide4).

Builds twin groups from matched and still open functions.

Changes from round_twins_wide3:
  * shape signature from disassembly: stack frame size, loop count, basic block
    count, callee kind sequence (callee addresses/names are wildcards), immediate
    constant buckets, record-offset buckets and rip-ref buckets;
  * groups are kept when at least one member is matched (source skeleton) and at
    least one member is open (not matched, not released);
  * size spread up to 96 bytes inside a group;
  * per-group verdict: "sibling" when members differ in constants, call targets
    or record offsets, "one-shape" when the only difference is size or register
    shape; sibling groups come first;
  * tags: object_factory, freetype_1409, lib_14086, protobuf_repeated_string,
    ucrt_vcruntime_thunk, tls_guard_static_init, fmod_null_getter,
    dense_library_run, library_module; class target or middleware;
  * matched functions and every released VA in queue/attempted are never open
    members, so nobody retries a known wall.

Writes work/scan/round_twins_wide4.json.

  python work/scan/round_twins_wide4_scan.py
"""
import collections
import csv
import json
import os
import pickle
import re
import subprocess
import sys
import time

sys.path.insert(0, 'tools')
import common  # noqa: E402
import capstone  # noqa: E402

CHAT = '2r-twin2'
OUT = 'work/scan/round_twins_wide4.json'
CACHE = os.path.join(os.environ.get('TEMP', 'C:/Users/Capta/AppData/Local/Temp'), 'wide4_cache.pkl')
MIN_SIZE, MAX_SIZE = 16, 2000
MIN_TOKENS = 5
MAX_SIZE_GAP = 96
MAX_GROUP = 200

OBJECT_FACTORIES = {
    '14075DD10', '14117AA50', '14117EC10', '14118AC60', '141236C40', '1412BE990', '141179DC0',
}
PROTO_STR = {
    '1412167E0', '141293970', '1411B35F0', '140745690', '1412B3660',
}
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
GAME_MODULES = {'D2Client', 'D2Game', 'D2Common', 'D2BackendServices', 'D2Render', 'D2Prism', 'D2BGS',
                'Fog', 'D2Analytics', 'D2Launch', 'D2CMP', 'D2Entity', 'Game', 'D2Sound', 'D2UI',
                'bsNetwork', 'Storm'}

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
img = common.Image(common.settings()['image'])
ROOT = common.ROOT


def kva(va):
    return common.va_key(va)[-9:]


def key(va):
    return str(va).upper().replace('0X', '').lstrip('0')


def git(*args):
    r = subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True)
    return r.stdout


def tree_names(dirname):
    out = set()
    for line in git('ls-tree', '--name-only', 'origin/main', 'queue/%s/' % dirname).decode('utf-8', 'replace').splitlines():
        base = line.rstrip('/').split('/')[-1]
        if base and base != '.gitkeep' and not base.startswith('.'):
            if base.endswith('.json'):
                base = base[:-5]
            out.add(base.upper())
    return out


def read_functions():
    raw = git('show', 'origin/main:build/functions.json')
    if raw:
        return json.loads(raw.decode('utf-8'))['functions'], True
    return json.load(open(os.path.join(ROOT, 'build', 'functions.json')))['functions'], False


def decode(va, size):
    try:
        data = img.read(int(va, 16) - common.BASE, size)
        ins = list(md.disasm(data, int(va, 16)))
    except Exception:
        return None
    return ins or None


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


def bchar(v):
    v = abs(int(v))
    if v == 0:
        return '0'
    if v <= 0x10:
        return 's'
    if v <= 0x100:
        return 'b'
    if v <= 0x10000:
        return 'w'
    if v <= 0xffffffff:
        return 'd'
    return 'q'


def s64(v):
    v &= 0xffffffffffffffff
    return v - (1 << 64) if v >= (1 << 63) else v


def byte_middleware(ins):
    txt = [(i.mnemonic, i.op_str) for i in ins]
    mns = [m for m, _ in txt]
    ops = ' ; '.join('%s %s' % t for t in txt)
    if 'cmove' in mns and ('test rcx, rcx' in ops) and re.search(r'lea rax, \[rcx', ops):
        return 'FMOD object getter/setter stub'
    if 'cmove' in mns and 'cvtps2pd' in mns and ('test edx, edx' in ops or 'movss' in mns):
        return 'FMOD field logger wrapper'
    non_nop = [m for m in mns if m not in ('nop', 'int3', 'ret', 'jmp')]
    if len(non_nop) <= 16 and any(m == 'call' for m in mns) and 'call qword ptr [rip' in ops:
        return 'platform import wrapper'
    if ops.count('lea r8, [rip') + ops.count('lea r9, [rip') + ops.count('lea rdx, [rip') >= 2 \
            and ('mov ecx,' in ops or 'mov ecx, ' in ops):
        return 'UCRT/vcruntime guard-dispatch thunk'
    return None


def analyze(ins, va, size, chk_targets):
    """Return (signature key, detail tuple, probe dict)."""
    lo, hi = int(va, 16), int(va, 16) + size
    frame = 0
    loops = 0
    targets = set()
    call_kinds = []
    callees = set()
    imms = []
    offs = []
    rip_refs = []
    tls = False
    for idx, i in enumerate(ins):
        mn = i.mnemonic
        ops = i.operands
        is_branch = mn.startswith('j') or mn in ('loop', 'loope', 'loopne')
        if i.bytes and i.bytes[0] in (0x64, 0x65):
            tls = True
        if mn == 'sub' and len(ops) == 2 and ops[0].type == capstone.x86.X86_OP_REG \
                and i.reg_name(ops[0].reg) == 'rsp' and ops[1].type == capstone.x86.X86_OP_IMM:
            if frame == 0:
                frame = ops[1].imm & 0xffffffff
        if mn == 'mov' and len(ops) == 2 and ops[0].type == capstone.x86.X86_OP_REG \
                and i.reg_name(ops[0].reg) in ('eax', 'rax') and ops[1].type == capstone.x86.X86_OP_IMM:
            for j in range(idx + 1, min(idx + 3, len(ins))):
                jj = ins[j]
                if jj.mnemonic == 'call' and jj.operands and jj.operands[0].type == capstone.x86.X86_OP_IMM \
                        and (jj.operands[0].imm & 0xffffffffffffffff) in chk_targets:
                    frame = ops[1].imm & 0xffffffff
                    break
        if mn == 'call':
            if ops and ops[0].type == capstone.x86.X86_OP_IMM:
                v = ops[0].imm & 0xffffffffffffffff
                if v in chk_targets:
                    call_kinds.append('K')
                else:
                    call_kinds.append('D')
                    callees.add(('D', v))
            elif ops and ops[0].type == capstone.x86.X86_OP_MEM and ops[0].mem.base and \
                    i.reg_name(ops[0].mem.base) == 'rip':
                tgt = (i.address + i.size + ops[0].mem.disp) & 0xffffffffffffffff
                call_kinds.append('I')
                callees.add(('I', tgt))
            else:
                call_kinds.append('R')
                callees.add(('R', i.op_str))
            continue
        if is_branch:
            if ops and ops[0].type == capstone.x86.X86_OP_IMM:
                v = ops[0].imm & 0xffffffffffffffff
                if lo <= v < hi:
                    targets.add(v)
                    if v <= i.address:
                        loops += 1
            continue
        for op in ops:
            if op.type == capstone.x86.X86_OP_IMM:
                imms.append(s64(op.imm))
            elif op.type == capstone.x86.X86_OP_MEM:
                base = i.reg_name(op.mem.base) if op.mem.base else ''
                seg = i.reg_name(op.mem.segment) if op.mem.segment else ''
                if seg in ('gs', 'fs'):
                    tls = True
                if base in ('rsp', 'rbp'):
                    continue
                if base == 'rip':
                    tgt = (i.address + i.size + op.mem.disp) & 0xffffffffffffffff
                    rip_refs.append(('R', tgt))
                elif base:
                    offs.append(op.mem.disp)
                else:
                    rip_refs.append(('A', op.mem.disp & 0xffffffffffffffff))
    blocks = 1 + len(targets)
    sig = (
        frame,
        loops,
        blocks,
        tuple(call_kinds),
        tuple(sorted(bchar(v) for v in imms)),
        tuple(sorted(('n' if d < 0 else 'p') + bchar(abs(d)) for d in offs)),
        tuple(sorted(bchar(t) for _, t in rip_refs)),
    )
    consts = tuple(sorted([('I', v) for v in imms] + rip_refs))
    off_detail = tuple(sorted(offs))
    detail = (tuple(sorted(callees)), consts, off_detail)
    probe = {'frame': frame, 'loops': loops, 'blocks': blocks, 'tls': tls,
             'mw': byte_middleware(ins)}
    return sig, detail, probe


def collect_analysis():
    state, size, name, order, module, fn_name = {}, {}, {}, [], {}, {}
    fns, from_git = read_functions()
    chk_targets = set()
    for e in fns:
        k = kva(e[0])
        state[k] = e[2]
        size[k] = e[1]
        nm = e[3] if len(e) > 3 and e[3] != 'leaf' else None
        name[k] = nm
        order.append(k)
        if nm:
            fn_name[k] = nm
            if 'chkstk' in str(nm).lower():
                chk_targets.add(int(e[0], 16))
    raw = git('show', 'origin/main:names.csv')
    if raw:
        for r in csv.DictReader(raw.decode('utf-8', 'replace').splitlines()):
            try:
                a = kva(r['address'])
            except Exception:
                continue
            if r.get('module'):
                module[a] = r['module']
    matched_set = tree_names('matched')
    excluded_release = set()
    for nm in ('attempted', 'submitted', 'claimed', 'untried'):
        excluded_release |= tree_names(nm)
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

    matched_rows, open_rows = [], []
    for e in fns:
        va, sz, st = e[0], e[1], e[2]
        k = kva(va)
        if st in ('missing', 'protected', 'stub'):
            continue
        if not (MIN_SIZE <= sz <= MAX_SIZE):
            continue
        nm = name.get(k)
        if k in matched_set:
            matched_rows.append((va, sz, k, nm))
        else:
            if k in skip or k in excluded_release:
                continue
            if k.startswith('1409') or k.startswith('14086'):
                continue
            open_rows.append((va, sz, k, nm))
    rows = [(va, sz, k, nm, True) for va, sz, k, nm in matched_rows] + \
           [(va, sz, k, nm, False) for va, sz, k, nm in open_rows]
    print('matched candidates %d, open candidates %d, total %d' % (
        len(matched_rows), len(open_rows), len(rows)), flush=True)

    origin_sha = git('rev-parse', 'origin/main').decode().strip()
    if os.environ.get('WIDE4_USE_CACHE') and os.path.exists(CACHE):
        try:
            d = pickle.load(open(CACHE, 'rb'))
            if d.get('sha') == origin_sha and d.get('rows') == rows:
                print('cache hit', flush=True)
                return d
        except Exception:
            pass

    t0 = time.time()
    seqs, sigs, details, probes, szmap = {}, {}, {}, {}, {}
    for va, sz, k, nm, is_m in rows:
        ins = decode(va, sz)
        if not ins:
            continue
        seq = tokens(ins)
        if len(seq) < MIN_TOKENS:
            continue
        sig, detail, probe = analyze(ins, va, sz, chk_targets)
        seqs[k] = seq
        sigs[k] = sig
        details[k] = detail
        probes[k] = probe
        szmap[k] = sz
        if len(seqs) % 10000 == 0:
            print('disassembled %d in %.1fs' % (len(seqs), time.time() - t0), flush=True)
    print('disassembled %d in %.1fs' % (len(seqs), time.time() - t0), flush=True)
    d = {'sha': origin_sha, 'seqs': seqs, 'sigs': sigs, 'details': details,
         'probes': probes, 'szmap': szmap, 'matched': matched_set,
         'name': name, 'module': module, 'state': state, 'fn_name': fn_name,
         'matched_rows': matched_rows, 'open_rows': open_rows, 'rows': rows}
    try:
        pickle.dump(d, open(CACHE, 'wb'))
    except Exception:
        pass
    return d


def main():
    t0 = time.time()
    d = collect_analysis()
    seqs, sigs, details = d['seqs'], d['sigs'], d['details']
    probes, szmap, matched_set = d['probes'], d['szmap'], d['matched']
    name, module, state, fn_name = d['name'], d['module'], d['state'], d['fn_name']
    rows = d['rows']
    open_set = set(k for _, _, k, _ in d['open_rows'])

    by_sig = collections.defaultdict(list)
    for k, s in sigs.items():
        by_sig[s].append(k)
    print('signature buckets %d, multi %d' % (
        len(by_sig), sum(1 for v in by_sig.values() if len(v) > 1)), flush=True)

    pair_count = 0
    groups = []
    for s, mem in by_sig.items():
        if len(mem) < 2:
            continue
        mem = sorted(mem, key=lambda k: (szmap[k], int(k, 16)))
        # split size chains so every group holds a size spread <= MAX_SIZE_GAP
        clusters, cur = [], [mem[0]]
        for k in mem[1:]:
            if szmap[k] - szmap[cur[0]] <= MAX_SIZE_GAP:
                cur.append(k)
            else:
                clusters.append(cur)
                cur = [k]
        clusters.append(cur)
        for cl in clusters:
            if len(cl) < 2:
                continue
            if len(cl) > MAX_GROUP:
                cl = cl[-MAX_GROUP:]
            mcnt = sum(1 for k in cl if k in matched_set)
            ocnt = len(cl) - mcnt
            if mcnt < 1 or ocnt < 1:
                continue
            # every matched member + every open member is one candidate pair
            pair_count += sum(1 for a in cl if a in matched_set) * ocnt
            verdict = 'sibling' if len(set(details[k] for k in cl)) > 1 else 'one-shape'
            members = []
            for k in cl:
                members.append({
                    'va': '0x' + k.rjust(16, '0'), 'size': szmap[k], 'tokens': len(seqs[k]),
                    'matched': k in matched_set, 'open': k in open_set,
                    'name': name.get(k), 'module': module.get(k),
                })
            mods = [module.get(k) for k in cl]
            known = [m for m in mods if m]
            lib_cnt = sum(1 for m in known if m in LIB_MODULES)
            game_cnt = sum(1 for m in known if m in GAME_MODULES)
            sigs_found = []
            if any(k in OBJECT_FACTORIES for k in cl):
                sigs_found.append('object_factory')
            if any(k.startswith('1409') for k in cl):
                sigs_found.append('freetype_1409')
            if any(k.startswith('14086') for k in cl):
                sigs_found.append('lib_14086')
            if any(k in PROTO_STR for k in cl) or any(m == 'protobuf' for m in known):
                sigs_found.append('protobuf_repeated_string')
            if any((probes[k]['mw'] and ('UCRT' in probes[k]['mw'] or 'import wrapper' in probes[k]['mw']))
                   for k in cl) or any(m == 'MSVC runtime' for m in known) or \
                    any('guard' in (fn_name.get(k) or '').lower() or 'vcruntime' in (fn_name.get(k) or '').lower()
                        or 'invalid_parameter' in (fn_name.get(k) or '').lower() for k in cl):
                sigs_found.append('ucrt_vcruntime_thunk')
            if any(probes[k]['tls'] or 'tls' in (fn_name.get(k) or '').lower() for k in cl):
                sigs_found.append('tls_guard_static_init')
            if any((probes[k]['mw'] and 'FMOD' in probes[k]['mw']) for k in cl) or \
                    any(m == 'FMOD' for m in known):
                sigs_found.append('fmod_null_getter')
            vnums = [int(k, 16) for k in cl]
            span = max(vnums) - min(vnums)
            density = span / max(1, len(cl) - 1)
            all_lib = known and all(m in LIB_MODULES for m in mods if m)
            if known and not game_cnt and lib_cnt >= 2 and lib_cnt * 2 >= len(known) and all_lib:
                sigs_found.append('library_module')
            if len(cl) >= 4 and not game_cnt and density <= 0x3000 and \
                    (lib_cnt >= 1 or any(state.get(k) == 'middleware' for k in cl)):
                sigs_found.append('dense_library_run')
            all_mw_state = all(state.get(k) == 'middleware' for k in cl)
            all_mw_shape = all(probes[k]['mw'] is not None for k in cl)
            all_dead = all(k in OBJECT_FACTORIES or k in PROTO_STR for k in cl)
            middleware = bool(sigs_found or all_mw_state or all_mw_shape or all_dead)
            if middleware:
                cls = 'middleware'
                if sigs_found:
                    reason = 'signals: ' + ', '.join(sigs_found)
                elif all_mw_state:
                    reason = 'all members are state middleware'
                elif all_mw_shape:
                    reason = 'all members match a middleware shape'
                else:
                    reason = 'all members are in a known dead set'
            else:
                cls = 'target'
                mw_cnt = sum(1 for k in cl if state.get(k) == 'middleware' or probes[k]['mw'] is not None
                             or module.get(k) in LIB_MODULES)
                reason = '%d/%d members library or middleware; %d game target(s)' % (
                    mw_cnt, len(cl), len(cl) - mw_cnt)
            # one-shape only if every member differs in size/register shape alone
            groups.append({
                'name': '',
                'verdict': verdict,
                'class': cls,
                'class_reason': reason,
                'signals': sigs_found,
                'count': len(cl),
                'matched_count': mcnt,
                'open_count': ocnt,
                'min_size': min(szmap[k] for k in cl),
                'max_size': max(szmap[k] for k in cl),
                'size_spread': max(szmap[k] for k in cl) - min(szmap[k] for k in cl),
                'frame': probes[cl[0]]['frame'],
                'loops': probes[cl[0]]['loops'],
                'blocks': probes[cl[0]]['blocks'],
                'members': members,
            })

    groups.sort(key=lambda g: (0 if g['verdict'] == 'sibling' else 1,
                               0 if g['class'] == 'target' else 1,
                               g['min_size'], g['max_size'], g['members'][0]['va']))
    for gi, g in enumerate(groups, 1):
        g['name'] = 'g%03d' % gi

    doc = {
        'chat': CHAT,
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'method': 'wide4 twin scan: disassembly shape signature (stack frame size, loop count, basic block count, callee kind sequence with wildcard callee addresses, immediate constant buckets, record-offset buckets, rip-ref buckets); one group per shared signature with size spread <= %d bytes, kept when at least one member is matched and at least one member is open (not matched, not in queue/attempted/submitted/claimed/untried); verdict sibling vs one-shape; tagged target/middleware' % MAX_SIZE_GAP,
        'origin_main': d['sha'],
        'candidate_count': len(rows),
        'tokenized_count': len(seqs),
        'matched_candidate_count': len(d['matched_rows']),
        'open_candidate_count': len(d['open_rows']),
        'pair_count': pair_count,
        'group_count': len(groups),
        'sibling_group_count': sum(1 for g in groups if g['verdict'] == 'sibling'),
        'one_shape_group_count': sum(1 for g in groups if g['verdict'] == 'one-shape'),
        'target_group_count': sum(1 for g in groups if g['class'] == 'target'),
        'middleware_group_count': sum(1 for g in groups if g['class'] == 'middleware'),
        'tag_counts': dict(collections.Counter(t for g in groups for t in g['signals'])),
        'groups': groups,
    }
    os.makedirs(os.path.dirname(os.path.join(ROOT, OUT)), exist_ok=True)
    json.dump(doc, open(os.path.join(ROOT, OUT), 'w'), indent=1)
    md_path = os.path.join(ROOT, OUT[:-5] + '.md')
    lines = []
    lines.append('# wide4 twin groups')
    lines.append('')
    lines.append('Generated: %s  ' % doc['generated'])
    lines.append('Origin/main: `%s`  ' % doc['origin_main'])
    lines.append('Method: %s' % doc['method'])
    lines.append('')
    lines.append('- candidates: %d (%d matched, %d open)' % (
        doc['candidate_count'], doc['matched_candidate_count'], doc['open_candidate_count']))
    lines.append('- groups: %d (sibling %d, one-shape %d)' % (
        doc['group_count'], doc['sibling_group_count'], doc['one_shape_group_count']))
    lines.append('- class: target %d, middleware %d' % (
        doc['target_group_count'], doc['middleware_group_count']))
    lines.append('- matched-open pairs: %d' % doc['pair_count'])
    lines.append('- tags: %s' % ', '.join('%s=%d' % (k, v) for k, v in sorted(doc['tag_counts'].items())))
    lines.append('')
    lines.append('Members: `VA(size,side)`, side M = matched skeleton, O = open. Sibling groups come first.')
    lines.append('')
    lines.append('| Group | Members | Sizes | Verdict | Target or middleware | Signals |')
    lines.append('|---|---|---|---|---|---|')
    for g in groups:
        parts = []
        for m in g['members']:
            parts.append('%s(%d,%s)' % (m['va'][-9:], m['size'], 'M' if m['matched'] else 'O'))
        if len(parts) > 10:
            mstr = ', '.join(parts[:10]) + ', +%d more' % (len(parts) - 10)
        else:
            mstr = ', '.join(parts)
        lines.append('| %s | %s | %d-%d | %s | %s | %s |' % (
            g['name'], mstr, g['min_size'], g['max_size'], g['verdict'], g['class'],
            ', '.join(g['signals']) if g['signals'] else '-'))
    lines.append('')
    open(os.path.join(ROOT, md_path), 'w').write('\n'.join(lines))
    print('wrote md', md_path)
    print('wrote %d groups (%d sibling, %d one-shape; %d target, %d middleware), matched-open pairs %d, %.1fs' % (
        len(groups), doc['sibling_group_count'], doc['one_shape_group_count'],
        doc['target_group_count'], doc['middleware_group_count'], pair_count,
        time.time() - t0), flush=True)
    print('tags:', doc['tag_counts'], flush=True)
    for g in groups[:25]:
        print('%s %-8s %-10s size %d-%d cnt %d/%d sig %s' % (
            g['name'], g['verdict'], g['class'], g['min_size'], g['max_size'],
            g['matched_count'], g['open_count'], ','.join(g['signals'])))


if __name__ == '__main__':
    sys.exit(main())
