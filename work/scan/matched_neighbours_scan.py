"""Matched-neighbour scan: open target functions with a matched twin.

For every open target in origin/main build/functions.json, find matched
functions (queue/matched) within 60 bytes of the same size that share most
of the same callees and constants. Rank by same callee set, smallest size
gap, same string set, same relocation set.

Writes work/scan/matched_neighbours.json and work/scan/matched_neighbours.md.
"""
import bisect
import collections
import csv
import glob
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

CHAT = '2r-mn'
OUT = 'work/scan/matched_neighbours.json'
CACHE = os.path.join(os.environ.get('TEMP', 'C:/Users/Capta/AppData/Local/Temp'), 'mn_cache.pkl')
MAX_SIZE_GAP = 12
MIN_SIZE, MAX_SIZE = 16, 4000
MIN_TOKENS = 4
CALLEE_JACCARD = 0.5
CONST_JACCARD = 0.5

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
img = common.Image(common.settings()['image'])
ROOT = common.ROOT


def kva(va):
    return common.va_key(va)[-9:]


def key(va):
    return str(va).upper().replace('0X', '').lstrip('0')


def git(*args):
    return subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True).stdout


def tree_names(dirname):
    out = {}
    raw = git('ls-tree', '--name-only', 'origin/main', 'queue/%s/' % dirname).decode('utf-8', 'replace')
    for line in raw.splitlines():
        base = line.rstrip('/').split('/')[-1]
        if base and base != '.gitkeep' and not base.startswith('.'):
            if base.endswith('.json'):
                base = base[:-5]
            out[base.upper()] = line
    return out


def read_functions():
    raw = git('show', 'origin/main:build/functions.json')
    return json.loads(raw.decode('utf-8'))['functions']


def released_set():
    """Every VA mentioned in the work/scan markdown lists or skip files."""
    skip = set()
    paths = []
    for pat in ('work/scan/*.md', 'work/scan/matched_neighbours_skip.txt', 'tools/skip_list.txt'):
        paths += glob.glob(os.path.join(ROOT, pat))
    for p in paths:
        if os.path.basename(p) in ('matched_neighbours.md', 'string_anchors.md'):
            continue
        try:
            txt = open(p, encoding='utf-8', errors='replace').read()
        except Exception:
            continue
        for m in re.findall(r'0x0*14[0-9A-Fa-f]{7}|(?<![0-9A-Fa-f])14[0-9A-Fa-f]{7}(?![0-9A-Fa-f])', txt):
            skip.add(key(m))
    # DO_NOT_TOUCH set in the wide4 scan script
    try:
        s = open(os.path.join(ROOT, 'work', 'scan', 'round_twins_wide4_scan.py')).read()
        m = re.search(r'DO_NOT_TOUCH = \{(.*?)\n\}', s, re.S)
        if m:
            for a in re.findall(r"'([0-9A-Fa-f]{8,9})'", m.group(1)):
                skip.add(key(a))
    except Exception:
        pass
    return skip


def decode(va, size):
    try:
        data = img.read(int(va, 16) - common.BASE, size)
        ins = list(md.disasm(data, int(va, 16)))
    except Exception:
        return None
    return ins or None


def printable_string(data):
    if len(data) < 4:
        return False
    end = data.find(b'\0')
    if end < 4:
        return False
    s = data[:end]
    if len(s) > 300:
        return False
    good = sum(1 for c in s if 32 <= c < 127 or c in (9, 10, 13))
    return good * 10 >= len(s) * 9


def analyze(ins, va, size):
    lo, hi = int(va, 16), int(va, 16) + size
    callees = set()
    consts = set()
    data_refs = set()
    strings = set()
    ins_count = len(ins)
    for i in ins:
        mn = i.mnemonic
        is_branch = mn.startswith('j') or mn in ('loop', 'loope', 'loopne')
        if mn == 'call':
            ops = i.operands
            if ops and ops[0].type == capstone.x86.X86_OP_IMM:
                callees.add(('D', ops[0].imm & 0xffffffffffffffff))
            elif ops and ops[0].type == capstone.x86.X86_OP_MEM and ops[0].mem.base and \
                    i.reg_name(ops[0].mem.base) == 'rip':
                tgt = (i.address + i.size + ops[0].mem.disp) & 0xffffffffffffffff
                callees.add(('I', tgt))
            else:
                callees.add(('R', i.op_str))
            continue
        if is_branch:
            continue
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_IMM:
                v = op.imm
                if v >= (1 << 63):
                    v -= (1 << 64)
                if v not in (0, 1, -1):
                    consts.add(v)
            elif op.type == capstone.x86.X86_OP_MEM:
                base = i.reg_name(op.mem.base) if op.mem.base else ''
                seg = i.reg_name(op.mem.segment) if op.mem.segment else ''
                if base in ('rsp', 'rbp') or seg in ('gs', 'fs'):
                    continue
                if base == 'rip':
                    tgt = (i.address + i.size + op.mem.disp) & 0xffffffffffffffff
                    data_refs.add(tgt)
                    if common.BASE <= tgt < common.BASE + 0x2000000:
                        try:
                            b = img.read(tgt - common.BASE, 300)
                            if printable_string(b):
                                strings.add(tgt)
                        except Exception:
                            pass
    return {
        'callees': frozenset(callees),
        'consts': frozenset(consts),
        'data_refs': frozenset(data_refs),
        'strings': frozenset(strings),
        'ins': ins_count,
    }


def load_data():
    fns = read_functions()
    state, size, name, order, module = {}, {}, {}, [], {}
    for e in fns:
        k = kva(e[0])
        state[k] = e[2]
        size[k] = e[1]
        name[k] = e[3] if len(e) > 3 and e[3] != 'leaf' else None
        order.append(k)
    raw = git('show', 'origin/main:names.csv')
    if raw:
        for r in csv.DictReader(raw.decode('utf-8', 'replace').splitlines()):
            try:
                a = kva(r['address'])
            except Exception:
                continue
            if r.get('module'):
                module[a] = r['module']
    matched_tree = tree_names('matched')
    held = {}
    for d in ('attempted', 'submitted', 'claimed', 'untried', 'equivalent'):
        held.update(tree_names(d))
    skip = released_set()
    origin_sha = git('rev-parse', 'origin/main').decode().strip()

    matched_rows, open_rows = [], []
    for e in fns:
        va, sz, st = e[0], e[1], e[2]
        k = kva(va)
        if st in ('missing', 'protected'):
            continue
        if not (MIN_SIZE <= sz <= MAX_SIZE):
            continue
        if k in matched_tree:
            if st == 'middleware':
                continue
            matched_rows.append((va, sz, k, name.get(k), st))
        else:
            if st == 'middleware':
                continue
            if k in held or k in skip:
                continue
            open_rows.append((va, sz, k, name.get(k), st))
    pool = [(va, sz, k, nm, st, True) for va, sz, k, nm, st in matched_rows] + \
           [(va, sz, k, nm, st, False) for va, sz, k, nm, st in open_rows]
    print('origin %s matched candidates %d open candidates %d total %d skipset %d' % (
        origin_sha[:10], len(matched_rows), len(open_rows), len(pool), len(skip)), flush=True)
    info = {
        'sha': origin_sha, 'state': state, 'size': size, 'name': name,
        'module': module, 'matched_rows': matched_rows, 'open_rows': open_rows,
        'pool': pool,
    }
    if os.environ.get('MN_USE_CACHE') and os.path.exists(CACHE):
        try:
            d = pickle.load(open(CACHE, 'rb'))
            if d.get('sha') == origin_sha and d.get('pool') == pool:
                d.update({'state': state, 'name': name, 'module': module})
                print('cache hit', flush=True)
                return d
        except Exception:
            pass
    feats = {}
    t0 = time.time()
    for va, sz, k, nm, st, is_m in pool:
        ins = decode(va, sz)
        if not ins or len(ins) < MIN_TOKENS:
            continue
        feats[k] = analyze(ins, va, sz)
        if len(feats) % 5000 == 0:
            print('disassembled %d in %.1fs' % (len(feats), time.time() - t0), flush=True)
    print('disassembled %d in %.1fs' % (len(feats), time.time() - t0), flush=True)
    info['feats'] = feats
    info['pool'] = pool
    try:
        pickle.dump(info, open(CACHE, 'wb'))
    except Exception:
        pass
    return info


def jaccard(a, b):
    if not a and not b:
        return 1.0
    if not a or not b:
        return 0.0
    return len(a & b) / len(a | b)


def main():
    t0 = time.time()
    d = load_data()
    feats = d['feats']
    state, module, name = d['state'], d['module'], d['name']
    open_set = set(k for _, _, k, _, _ in d['open_rows'])
    size = d['size']

    matched = [k for k in feats if k not in open_set]
    opens = [k for k in feats if k in open_set]
    print('analyzed matched %d open %d' % (len(matched), len(opens)), flush=True)

    # inverted indexes on callees and constants for matched
    inv_c = collections.defaultdict(list)
    inv_k = collections.defaultdict(list)
    matched_sorted = sorted(matched, key=lambda k: size[k])
    m_sizes = [size[k] for k in matched_sorted]
    for k in matched:
        f = feats[k]
        for t in f['callees']:
            inv_c[t].append(k)
        for t in f['consts']:
            inv_k[t].append(k)
    print('index callee tokens %d const tokens %d' % (len(inv_c), len(inv_k)), flush=True)

    pairs = []
    cand_checks = 0
    for ok in opens:
        fo = feats[ok]
        so = size[ok]
        lo = bisect.bisect_left(m_sizes, so - MAX_SIZE_GAP)
        hi = bisect.bisect_right(m_sizes, so + MAX_SIZE_GAP)
        window = matched_sorted[lo:hi]
        if not window:
            continue
        # candidate generation: gather from shared callees / consts when index is small enough
        cand = set()
        if fo['callees']:
            for t in fo['callees']:
                lst = inv_c.get(t)
                if lst is not None and len(lst) <= 15000:
                    cand.update(lst)
        if not cand:
            for t in fo['consts']:
                lst = inv_k.get(t)
                if lst is not None and len(lst) <= 4000:
                    cand.update(lst)
        if not cand:
            cand = set(window)
        # restrict to size window via set of window only when candidate set is small; else filter by size
        if len(cand) > len(window):
            cand = set(cand.intersection(window))
        for mk in cand:
            if abs(size[mk] - so) > MAX_SIZE_GAP:
                continue
            fm = feats[mk]
            cj = jaccard(fo['callees'], fm['callees'])
            if cj < CALLEE_JACCARD:
                continue
            kj = jaccard(fo['consts'], fm['consts'])
            if kj < CONST_JACCARD:
                continue
            shared_c = len(fo['callees'] & fm['callees'])
            shared_k = len(fo['consts'] & fm['consts'])
            # drop vacuous pairs: require a shared callee or at least two shared constants
            if shared_c == 0 and shared_k < 2:
                continue
            cand_checks += 1
            same_callees = (fo['callees'] == fm['callees'] and len(fo['callees']) > 0)
            same_consts = (fo['consts'] == fm['consts'])
            same_strings = (fo['strings'] == fm['strings'])
            same_refs = (fo['data_refs'] == fm['data_refs'])
            if not same_strings:
                continue
            if len(fo['data_refs']) != len(fm['data_refs']):
                continue
            if module.get(ok) and module.get(mk) and module.get(ok) != module.get(mk):
                continue
            if not (shared_c > 0 or (fo['strings'] and same_strings)):
                continue
            gap = abs(size[mk] - so)
            pairs.append({
                'open': '0x' + ok.rjust(16, '0'),
                'matched': '0x' + mk.rjust(16, '0'),
                'open_key': ok, 'matched_key': mk,
                'open_size': so, 'matched_size': size[mk], 'size_gap': gap,
                'same_callees': same_callees,
                'same_consts': same_consts,
                'same_strings': same_strings,
                'same_refs': same_refs,
                'open_refs': len(fo['data_refs']),
                'matched_refs': len(fm['data_refs']),
                'callee_jaccard': round(cj, 3),
                'const_jaccard': round(kj, 3),
                'open_state': state.get(ok),
                'matched_state': state.get(mk),
                'open_module': module.get(ok),
                'matched_module': module.get(mk),
                'open_name': name.get(ok),
                'matched_name': name.get(mk),
                'open_callees': len(fo['callees']),
                'matched_callees': len(fm['callees']),
                'open_consts': len(fo['consts']),
                'matched_consts': len(fm['consts']),
                'open_strings': len(fo['strings']),
                'matched_strings': len(fm['strings']),
            })
    pairs.sort(key=lambda p: (
        p['open_size'],
        p['size_gap'],
        -p['callee_jaccard'],
        -p['const_jaccard'],
        int(p['open_key'], 16),
        int(p['matched_key'], 16),
    ))
    unique_opens = len(set(p['open_key'] for p in pairs))
    unique_matched = len(set(p['matched_key'] for p in pairs))
    same_callee_pairs = sum(1 for p in pairs if p['same_callees'])
    same_string_pairs = sum(1 for p in pairs if p['same_strings'])
    same_ref_pairs = sum(1 for p in pairs if p['same_refs'])
    print('pairs %d unique open %d unique matched %d same_callees %d same_strings %d same_refs %d checks %d in %.1fs' % (
        len(pairs), unique_opens, unique_matched, same_callee_pairs, same_string_pairs,
        same_ref_pairs, cand_checks, time.time() - t0), flush=True)

    # per-open best pair summary
    best_by_open = {}
    for idx, p in enumerate(pairs):
        best_by_open.setdefault(p['open_key'], idx)

    doc = {
        'chat': CHAT,
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'origin_main': d['sha'],
        'method': 'open target functions (state not middleware/protected/missing, not in origin queue matched/attempted/submitted/claimed/untried/equivalent, not on any work/scan released list) paired with origin queue/matched functions with size gap <= %d bytes, same string set, same relocation count, same area (shared callee family or non-empty same string set, and no differing known module), callee-set Jaccard >= %.2f and constant-set Jaccard >= %.2f, with at least one shared callee or two shared constants; sorted smallest open body first, then smallest size gap' % (
            MAX_SIZE_GAP, CALLEE_JACCARD, CONST_JACCARD),
        'counts': {
            'matched_candidates': len(d['matched_rows']),
            'open_candidates': len(d['open_rows']),
            'analyzed_matched': len(matched),
            'analyzed_open': len(opens),
            'pairs': len(pairs),
            'unique_open': unique_opens,
            'unique_matched': unique_matched,
            'same_callee_set_pairs': same_callee_pairs,
            'same_string_set_pairs': same_string_pairs,
            'same_relocation_set_pairs': same_ref_pairs,
        },
        'pairs': pairs,
    }
    json.dump(doc, open(os.path.join(ROOT, OUT), 'w'), indent=1)

    md_path = os.path.join(ROOT, OUT[:-5] + '.md')
    lines = []
    lines.append('# Matched-neighbour open targets')
    lines.append('')
    lines.append('Generated: %s  ' % doc['generated'])
    lines.append('Origin/main: `%s`  ' % doc['origin_main'])
    lines.append('Method: %s' % doc['method'])
    lines.append('')
    c = doc['counts']
    lines.append('- open target candidates: %d (%d analyzed)' % (c['open_candidates'], c['analyzed_open']))
    lines.append('- matched candidates: %d (%d analyzed)' % (c['matched_candidates'], c['analyzed_matched']))
    lines.append('- pairs found: **%d** (%d unique open targets, %d unique matched neighbours)' % (
        c['pairs'], c['unique_open'], c['unique_matched']))
    lines.append('- pairs with identical callee set: %d' % c['same_callee_set_pairs'])
    lines.append('- pairs with identical string set: %d' % c['same_string_set_pairs'])
    lines.append('- pairs with identical relocation set: %d' % c['same_relocation_set_pairs'])
    lines.append('')
    lines.append('Rank: smallest open body first, then smallest size gap.')
    lines.append('')
    lines.append('| Rank | Open VA | Open B | Matched VA | Matched B | Gap | Same callees | Callee J | Const J | Same strings | Same relocs | Open state |')
    lines.append('|---:|---|---:|---|---:|---:|---|---:|---:|---|---|---|')
    limit = 250
    for i, p in enumerate(pairs[:limit], 1):
        lines.append('| %d | 0x%s | %d | 0x%s | %d | %d | %s | %.2f | %.2f | %s | %s | %s |' % (
            i, p['open'][2:], p['open_size'], p['matched'][2:], p['matched_size'], p['size_gap'],
            'yes' if p['same_callees'] else 'no', p['callee_jaccard'], p['const_jaccard'],
            'yes' if p['same_strings'] else 'no', 'yes' if p['same_refs'] else 'no',
            p['open_state']))
    if len(pairs) > limit:
        lines.append('')
        lines.append('Showing top %d of %d pairs; full list in `matched_neighbours.json`.' % (limit, len(pairs)))
    lines.append('')
    # best pair per open target, top 80
    lines.append('## Best pair per open target')
    lines.append('')
    lines.append('| Open VA | Open B | Matched VA | Matched B | Gap | Same callees | Callee J | Const J |')
    lines.append('|---|---:|---|---:|---:|---|---:|---:|')
    best_idx = sorted(best_by_open.values(), key=lambda i: (
        0 if pairs[i]['same_callees'] else 1, pairs[i]['size_gap'],
        0 if pairs[i]['same_strings'] else 1, 0 if pairs[i]['same_refs'] else 1,
        -pairs[i]['callee_jaccard'], -pairs[i]['const_jaccard']))
    for i in best_idx[:80]:
        p = pairs[i]
        lines.append('| 0x%s | %d | 0x%s | %d | %d | %s | %.2f | %.2f |' % (
            p['open'][2:], p['open_size'], p['matched'][2:], p['matched_size'], p['size_gap'],
            'yes' if p['same_callees'] else 'no', p['callee_jaccard'], p['const_jaccard']))
    lines.append('')
    open(md_path, 'w').write('\n'.join(lines))
    print('wrote', md_path, flush=True)
    for i, p in enumerate(pairs[:30], 1):
        print('%2d O 0x%s(%d,%s) M 0x%s(%d,%s) gap %d callees %s cj %.2f kj %.2f str %s refs %s' % (
            i, p['open'][2:], p['open_size'], p['open_state'], p['matched'][2:], p['matched_size'],
            p['matched_state'], p['size_gap'], 'SAME' if p['same_callees'] else 'no',
            p['callee_jaccard'], p['const_jaccard'],
            'SAME' if p['same_strings'] else 'no', 'SAME' if p['same_refs'] else 'no'), flush=True)


if __name__ == '__main__':
    sys.exit(main())
