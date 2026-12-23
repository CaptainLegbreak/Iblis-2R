"""Relaxed duplicate-body scan (Round 14).

Uses the same normalised bodies and open/matched status rules as dup_bodies.py.
Rules are kept separate:

  Rule A: same size, same instruction count, <=4 differing normalised bytes
          (addresses and relocations already blanked by normalise()).
  Rule B: |size difference| <=4 and |instruction count difference| <=1.
  Rule C: same size and |instruction count difference| <=2.

Writes work/scan/dup_relaxed.json and work/scan/dup_relaxed.md.
"""
import collections
import hashlib
import json
import os
import sys
import time

sys.path.insert(0, 'work/scan')
import dup_bodies as db  # noqa: E402
import common  # noqa: E402

ROOT = common.ROOT
OUT_JSON = os.path.join(ROOT, 'work', 'scan', 'dup_relaxed.json')
OUT_MD = os.path.join(ROOT, 'work', 'scan', 'dup_relaxed.md')


class UF:
    def __init__(self, n):
        self.p = list(range(n))

    def find(self, x):
        p = self.p
        while p[x] != x:
            p[x] = p[p[x]]
            x = p[x]
        return x

    def union(self, a, b):
        ra, rb = self.find(a), self.find(b)
        if ra != rb:
            self.p[rb] = ra


def key_norm_va(k):
    return k.upper().lstrip('0') or '0'


def read_skip_keys():
    files = ['tools/skip_list.txt', 'work/scan/matched_neighbours_skip.txt',
             'work/scan/string_anchors_skip.txt']
    out = set()
    for rel in files:
        path = os.path.join(ROOT, rel)
        if not os.path.exists(path):
            continue
        for line in open(path, encoding='utf-8', errors='replace'):
            s = line.strip()
            if not s or s.startswith('#'):
                continue
            tok = s.split()[0]
            if tok.lower().startswith('0x'):
                tok = tok[2:]
            tok = tok.upper().lstrip('0') or '0'
            if len(tok) <= 9:
                out.add(tok)
    return out


def make_groups(uf, rows, rule):
    buckets = collections.defaultdict(list)
    for i, r in enumerate(rows):
        if r.get('norm') is None:
            continue
        buckets[uf.find(i)].append(i)
    groups = []
    for root, idxs in buckets.items():
        if len(idxs) < 2:
            continue
        mem = [rows[i] for i in idxs]
        mem.sort(key=lambda r: int(r['va'], 16))
        members = []
        for r in mem:
            members.append({
                'va': r['va'], 'key': r['key'], 'size': r['size'],
                'state': r['state'], 'status': r['status'],
                'module': r['module'], 'family': r['family'],
                'queue': r['queue'], 'nins': r['nins'],
            })
        cnt = collections.Counter(m['status'] for m in members)
        op, ma, ot = cnt.get('open', 0), cnt.get('matched', 0), cnt.get('other', 0)
        if op and ma:
            cat = 'mixed'
        elif op:
            cat = 'open_only'
        elif ma:
            cat = 'matched_only'
        else:
            cat = 'other_only'
        sizes = [m['size'] for m in members]
        nins = sorted(set(m['nins'] for m in members))
        groups.append({
            'category': cat,
            'rule': rule,
            'size': max(sizes) if len(set(sizes)) == 1 else '%d-%d' % (min(sizes), max(sizes)),
            'nins': nins[0] if len(nins) == 1 else '%d-%d' % (nins[0], nins[-1]),
            'member_count': len(members),
            'open_count': op,
            'matched_count': ma,
            'other_count': ot,
            'family_tag': '+'.join(sorted(set(m['family'] for m in members))),
            'members': members,
        })
    order = {'mixed': 0, 'open_only': 1, 'matched_only': 2, 'other_only': 3}
    groups.sort(key=lambda g: (order[g['category']], -g['open_count'], -g['member_count'],
                               int(g['members'][0]['key'], 16)))
    for i, g in enumerate(groups, 1):
        g['id'] = '%s%04d' % (rule[-1].upper(), i)
    return groups


def rule_stats(groups, exact_member_to_gid, exact_sets):
    useful = [g for g in groups if g['open_count'] > 0]
    open_keys = set()
    open_mixed, open_only = set(), set()
    for g in groups:
        for m in g['members']:
            if m['status'] == 'open':
                open_keys.add(m['key'])
                if g['category'] == 'mixed':
                    open_mixed.add(m['key'])
                elif g['category'] == 'open_only':
                    open_only.add(m['key'])
    overlap_groups = 0
    overlap_exact_gids = set()
    overlap_member_keys = set()
    overlap_open_keys = set()
    same_membership = 0
    for g in groups:
        gids = set()
        keys = set()
        for m in g['members']:
            k = m['key']
            keys.add(k)
            for eg in exact_member_to_gid.get(k, ()):
                gids.add(eg)
        if gids:
            overlap_groups += 1
            overlap_exact_gids.update(gids)
            overlap_member_keys.update(keys)
            for m in g['members']:
                if m['status'] == 'open':
                    overlap_open_keys.add(m['key'])
            gset = frozenset(keys)
            if any(exact_sets.get(eg) == gset for eg in gids):
                same_membership += 1
    return {
        'groups_found': len(groups),
        'groups_with_open_member': len(useful),
        'open_functions_covered': len(open_keys),
        'open_functions_covered_mixed': len(open_mixed),
        'open_functions_covered_open_only': len(open_only),
        'overlap_with_exact': {
            'exact_groups_total': len(exact_sets),
            'groups_overlapping_exact': overlap_groups,
            'exact_groups_overlapped': len(overlap_exact_gids),
            'shared_member_functions': len(overlap_member_keys),
            'shared_open_functions': len(overlap_open_keys),
            'groups_with_same_member_set_as_exact': same_membership,
        },
    }


def main():
    t0 = time.time()
    fns, from_git = db.read_functions()
    origin_sha = db.git('rev-parse', 'origin/main').decode().strip()
    modules = db.read_modules()
    queues = {q: db.tree_names(q) for q in
              ('matched', 'attempted', 'submitted', 'claimed', 'untried', 'equivalent')}
    held = set().union(*queues.values())
    queue_of = {}
    for q, ks in queues.items():
        for k in ks:
            queue_of.setdefault(k, []).append(q)

    rows = []
    for e in fns:
        va, sz, st = e[0], e[1], e[2]
        k = db.kva(va)
        module = modules.get(k)
        rows.append({
            'key': k, 'va': va, 'size': sz, 'state': st, 'module': module,
            'status': db.status_member(k, st, queues['matched'], held, queue_of),
            'family': db.family_member(st, module, k),
            'queue': queue_of.get(k, []), 'norm': None, 'nins': 0,
        })
    print('functions', len(rows), 'origin', origin_sha[:10], 'source', 'origin' if from_git else 'local', flush=True)
    skipped = []
    for idx, r in enumerate(rows):
        try:
            norm = db.normalise(int(r['va'], 16), r['size'])
        except Exception as exc:
            norm = None
            skipped.append({'va': r['va'], 'reason': str(exc)[:120]})
        if norm is None:
            if not any(s['va'] == r['va'] for s in skipped):
                skipped.append({'va': r['va'], 'reason': 'no decoded body'})
        else:
            r['norm'], r['nins'] = norm
        if (idx + 1) % 15000 == 0:
            print('normalised %d/%d in %.1fs' % (idx + 1, len(rows), time.time() - t0), flush=True)

    # Exact-rule groups (same normalised-bytes hash) for overlap.
    exact_member_to_gid = {}
    exact_sets = {}
    exact_buckets = collections.defaultdict(list)
    for i, r in enumerate(rows):
        if r['norm'] is not None:
            exact_buckets[hashlib.sha1(r['norm']).hexdigest()].append(i)
    exact_gid = 0
    exact_open = set()
    for h, idxs in exact_buckets.items():
        if len(idxs) < 2:
            continue
        exact_gid += 1
        eg = 'E%04d' % exact_gid
        keys = frozenset(rows[i]['key'] for i in idxs)
        exact_sets[eg] = keys
        for i in idxs:
            exact_member_to_gid.setdefault(rows[i]['key'], []).append(eg)
            if rows[i]['status'] == 'open':
                exact_open.add(rows[i]['key'])

    # Rule A: same size, same instruction count, <=4 differing normalised bytes.
    ufA = UF(len(rows))
    buckets = collections.defaultdict(list)
    for i, r in enumerate(rows):
        if r['norm'] is not None:
            buckets[(r['size'], r['nins'])].append(i)

    def ham_le4(a, b):
        if len(a) != len(b):
            return False
        d = 0
        for x, y in zip(a, b):
            if x != y:
                d += 1
                if d > 4:
                    return False
        return True

    pairs_checked = 0
    for bkey, idxs in buckets.items():
        n = len(idxs)
        if n < 2:
            continue
        L = len(rows[idxs[0]]['norm'])
        if L <= 4:
            for x in range(n):
                for y in range(x + 1, n):
                    ufA.union(idxs[x], idxs[y])
            continue
        if n <= 64:
            for x in range(n):
                a = rows[idxs[x]]['norm']
                for y in range(x + 1, n):
                    pairs_checked += 1
                    b = rows[idxs[y]]['norm']
                    if ham_le4(a, b):
                        ufA.union(idxs[x], idxs[y])
            continue
        # Pigeonhole: 5 disjoint chunks; <=4 differing bytes means one chunk is equal.
        bounds = [int(k * L / 5) for k in range(6)]
        seen = set()
        for c in range(5):
            lo, hi = bounds[c], bounds[c + 1]
            if hi <= lo:
                continue
            cmap = collections.defaultdict(list)
            for pos, ridx in enumerate(idxs):
                cmap[rows[ridx]['norm'][lo:hi]].append(pos)
            for lst in cmap.values():
                if len(lst) < 2:
                    continue
                for x in range(len(lst)):
                    for y in range(x + 1, len(lst)):
                        p, q = lst[x], lst[y]
                        if p > q:
                            p, q = q, p
                        if (p, q) in seen:
                            continue
                        seen.add((p, q))
                        pairs_checked += 1
                        if ham_le4(rows[idxs[p]]['norm'], rows[idxs[q]]['norm']):
                            ufA.union(idxs[p], idxs[q])
        del seen
    groupsA = make_groups(ufA, rows, 'rule_A')
    print('rule A groups', len(groupsA), 'pairs_checked', pairs_checked, '%.1fs' % (time.time() - t0), flush=True)

    # Rule B: size diff <=4, instruction count diff <=1.
    ufB = UF(len(rows))
    cells = collections.defaultdict(list)
    for i, r in enumerate(rows):
        if r['norm'] is not None:
            cells[(r['size'], r['nins'])].append(i)
    cell_rep = {}
    for ck, idxs in cells.items():
        rep = idxs[0]
        cell_rep[ck] = rep
        for i in idxs[1:]:
            ufB.union(rep, i)
    for (sz, ni), rep in cell_rep.items():
        for ds in range(-4, 5):
            for dn in range(-1, 2):
                ck = (sz + ds, ni + dn)
                if ck in cell_rep and ck != (sz, ni):
                    ufB.union(rep, cell_rep[ck])
    groupsB = make_groups(ufB, rows, 'rule_B')
    print('rule B groups', len(groupsB), '%.1fs' % (time.time() - t0), flush=True)

    # Rule C: same size, instruction count diff <=2.
    ufC = UF(len(rows))
    by_size = collections.defaultdict(dict)
    for i, r in enumerate(rows):
        if r['norm'] is not None:
            by_size[r['size']].setdefault(r['nins'], []).append(i)
    for sz, d in by_size.items():
        for ni, idxs in d.items():
            rep = idxs[0]
            for i in idxs[1:]:
                ufC.union(rep, i)
        for ni in sorted(d):
            for dn in (1, 2):
                if ni + dn in d:
                    ufC.union(d[ni][0], d[ni + dn][0])
    groupsC = make_groups(ufC, rows, 'rule_C')
    print('rule C groups', len(groupsC), '%.1fs' % (time.time() - t0), flush=True)

    rule_info = {
        'rule_A': {
            'definition': 'same size, same instruction count, <=4 differing normalised bytes (addresses and relocations masked)',
            'stats': rule_stats(groupsA, exact_member_to_gid, exact_sets), 'groups': groupsA,
        },
        'rule_B': {
            'definition': 'size difference <=4 bytes and instruction count difference <=1',
            'stats': rule_stats(groupsB, exact_member_to_gid, exact_sets), 'groups': groupsB,
        },
        'rule_C': {
            'definition': 'same size and instruction count difference <=2',
            'stats': rule_stats(groupsC, exact_member_to_gid, exact_sets), 'groups': groupsC,
        },
    }

    skip_keys = read_skip_keys()
    # Best 5 open members from Rule A, smallest first, skipping skip files.
    openA = {}
    for g in groupsA:
        for m in g['members']:
            if m['status'] == 'open' and m['key'] not in skip_keys:
                openA.setdefault(m['key'], (g['id'], m['size'], m['nins'], g['open_count']))
    triage = []
    for k, (gid, sz, ni, oc) in sorted(openA.items(), key=lambda kv: (kv[1][1], int(kv[0], 16)))[:5]:
        triage.append({'key': k, 'va': '0x%016X' % int(k, 16),
                       'size': sz, 'nins': ni, 'rule_A_group': gid, 'group_open_count': oc})

    total_open = sum(1 for r in rows if r['status'] == 'open')
    doc = {
        'chat': '2r-dup', 'round': 14,
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'origin_main': origin_sha,
        'functions_source': 'origin/main:build/functions.json' if from_git else 'build/functions.json',
        'functions_total': len(rows),
        'decoded_total': sum(1 for r in rows if r['norm'] is not None),
        'skipped': skipped,
        'normalise_rule': 'same as dup_bodies.py: blank 4-byte direct call/jump targets, 4-byte RIP-relative displacements, 8-byte/4-byte absolute image addresses, ignore leading padding and epilogue (trailing padding and final ret)',
        'open_functions_total': total_open,
        'exact_rule_recomputed': {
            'groups_found': len(exact_sets),
            'groups_with_open_member': sum(1 for keys in exact_sets.values()
                                           if any(next((r['status'] for r in rows if r['key'] == k), None) == 'open' for k in keys)),
            'open_functions_covered': len(exact_open),
            'open_functions_covered_keys': sorted(exact_open),
        },
        'skip_file_keys': sorted(skip_keys),
        'rule_A_triage_open_members': triage,
        'rules': rule_info,
    }
    json.dump(doc, open(OUT_JSON, 'w', encoding='utf-8'), indent=1, ensure_ascii=False)

    lines = ['# Relaxed duplicate-body scan (Round 14)', '',
             'Generated: %s  ' % doc['generated'],
             'Origin/main: `%s`  ' % origin_sha,
             'Functions source: `%s` (%d functions, %d decoded, %d skipped)  ' % (
                 doc['functions_source'], len(rows), doc['decoded_total'], len(skipped)),
             'Normalise rule: %s  ' % doc['normalise_rule'],
             'Exact rule recomputed: %d groups, %d groups with open member, %d open functions covered  ' % (
                 len(exact_sets), doc['exact_rule_recomputed']['groups_with_open_member'],
                 len(exact_open)),
             'Open functions total: %d  ' % total_open,
             'Skip-file keys: %d  ' % len(skip_keys), '']
    for rname in ('rule_A', 'rule_B', 'rule_C'):
        ri = rule_info[rname]
        st = ri['stats']
        ov = st['overlap_with_exact']
        lines.append('## %s' % rname)
        lines.append('')
        lines.append('- Definition: %s' % ri['definition'])
        lines.append('- Groups found: **%d**' % st['groups_found'])
        lines.append('- Groups with an open member: **%d**' % st['groups_with_open_member'])
        lines.append('- Open functions covered: **%d** (mixed %d, open-only %d)' % (
            st['open_functions_covered'], st['open_functions_covered_mixed'],
            st['open_functions_covered_open_only']))
        lines.append('- Overlap with exact-rule groups: %d groups overlap; %d exact groups touched; %d shared member functions; %d shared open functions; %d same member set' % (
            ov['groups_overlapping_exact'], ov['exact_groups_overlapped'],
            ov['shared_member_functions'], ov['shared_open_functions'],
            ov['groups_with_same_member_set_as_exact']))
        lines.append('')
    lines.append('## Rule A smallest open members selected for triage (skip files excluded)')
    lines.append('')
    if triage:
        for t in triage:
            lines.append('- `%s` — size %d B, %d ins, group %s (open members %d)' % (
                t['key'], t['size'], t['nins'], t['rule_A_group'], t['group_open_count']))
    else:
        lines.append('None.')
    lines.append('')
    for rname in ('rule_A', 'rule_B', 'rule_C'):
        lines.append('## %s useful groups with open members' % rname)
        lines.append('')
        gs = [g for g in rule_info[rname]['groups'] if g['open_count'] > 0]
        if not gs:
            lines.append('None.')
            lines.append('')
            continue
        for g in gs[:80]:
            openms = [m['key'] for m in g['members'] if m['status'] == 'open']
            lines.append('- **%s** — size %s B, ins %s, family `%s`; members %d (open %d, matched %d, other %d); open: %s' % (
                g['id'], g['size'], g['nins'], g['family_tag'], g['member_count'],
                g['open_count'], g['matched_count'], g['other_count'], ', '.join(openms)))
        if len(gs) > 80:
            lines.append('- ... %d more open-member groups in JSON' % (len(gs) - 80))
        lines.append('')
    open(OUT_MD, 'w', encoding='utf-8').write('\n'.join(lines))
    for rname in ('rule_A', 'rule_B', 'rule_C'):
        st = rule_info[rname]['stats']
        print(rname, 'groups', st['groups_found'], 'useful', st['groups_with_open_member'],
              'open', st['open_functions_covered'], 'overlap', st['overlap_with_exact'], flush=True)
    print('triage', [(t['key'], t['size'], t['rule_A_group']) for t in triage], flush=True)
    print('done in %.1fs' % (time.time() - t0), flush=True)


if __name__ == '__main__':
    main()
