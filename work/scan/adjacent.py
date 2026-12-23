"""Position-based supply: open functions next to matched functions in the image.

Reads origin/main build/functions.json (falling back to local), sorts every
function by VA, and for each open function finds the nearest matched function
before and after it. Keeps pairs within 0x400 bytes. Skip-file VAs are removed.
Groups pairs by matched function. Writes adjacent.json and adjacent.md.
"""
import bisect
import collections
import csv
import json
import os
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import common  # noqa: E402

OUT_JSON = os.path.join(ROOT, 'work', 'scan', 'adjacent.json')
OUT_MD = os.path.join(ROOT, 'work', 'scan', 'adjacent.md')
LIMIT = 0x400


def git(*args):
    return subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True).stdout


def kva(va):
    return common.va_key(va)[-9:].upper()


def read_functions():
    raw = git('show', 'origin/main:build/functions.json')
    from_git = bool(raw)
    if not raw:
        raw = open(os.path.join(ROOT, 'build', 'functions.json'), 'rb').read()
    return json.loads(raw.decode('utf-8'))['functions'], from_git


def read_modules():
    mods = {}
    raw = git('show', 'origin/main:names.csv')
    if raw:
        for r in csv.DictReader(raw.decode('utf-8', 'replace').splitlines()):
            try:
                a = kva(r['address'])
            except Exception:
                continue
            if r.get('module'):
                mods[a] = r['module']
    return mods


def tree_names(dirname):
    out = set()
    raw = git('ls-tree', '--name-only', 'origin/main', 'queue/%s/' % dirname).decode('utf-8', 'replace')
    for line in raw.splitlines():
        base = line.rstrip('/').split('/')[-1]
        if base and base != '.gitkeep' and not base.startswith('.'):
            if base.endswith('.json'):
                base = base[:-5]
            out.add(base.upper())
    return out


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


def family_member(state, module, key):
    if module:
        return module
    if key.startswith('1409'):
        return 'freetype_1409'
    if state in ('unattributed', 'named_unfiled'):
        return 'game'
    return state or 'unknown'


def main():
    t0 = time.time()
    fns, from_git = read_functions()
    origin_sha = git('rev-parse', 'origin/main').decode().strip()
    modules = read_modules()
    queues = {q: tree_names(q) for q in
              ('matched', 'attempted', 'submitted', 'claimed', 'untried', 'equivalent')}
    held = set().union(*queues.values())
    queue_of = {}
    for q, ks in queues.items():
        for k in ks:
            queue_of.setdefault(k, []).append(q)
    skip_keys = read_skip_keys()
    adj_skip = set()
    adj_skip_path = os.path.join(ROOT, 'work', 'scan', 'adjacent_skip.txt')
    if os.path.exists(adj_skip_path):
        for line in open(adj_skip_path, encoding='utf-8', errors='replace'):
            s = line.split('#')[0].strip()
            if s:
                tok = s.split()[0].lower().replace('0x', '').upper().lstrip('0')
                if tok:
                    adj_skip.add(tok)
    skip_keys = skip_keys | adj_skip
    matched = queues['matched']

    rows = []
    for e in fns:
        va, size, state = e[0], e[1], e[2]
        key = kva(va)
        module = modules.get(key)
        if key in matched:
            status = 'matched'
        elif state in ('middleware', 'protected', 'missing'):
            status = 'other'
        elif key in held:
            status = 'other'
        else:
            status = 'open'
        rows.append({
            'key': key, 'va': va, 'vaint': int(va, 16), 'size': size,
            'state': state, 'status': status, 'module': module,
            'family': family_member(state, module, key),
            'queue': queue_of.get(key, []),
        })
    rows.sort(key=lambda r: r['vaint'])
    by_key = {r['key']: r for r in rows}
    matched_rows = [r for r in rows if r['status'] == 'matched']
    matched_vas = [r['vaint'] for r in matched_rows]
    print('functions', len(rows), 'origin', origin_sha[:10], 'source', 'origin' if from_git else 'local',
          'matched', len(matched_rows), flush=True)

    def matched_json(r):
        return {
            'key': r['key'], 'va': r['va'], 'size': r['size'], 'state': r['state'],
            'family': r['family'], 'module': r['module'],
            'source': 'queue/matched/%s/candidate.cpp' % r['key'],
        }

    pairs = []
    skipped_open = 0
    for r in rows:
        if r['status'] != 'open':
            continue
        if r['key'] in skip_keys:
            skipped_open += 1
            continue
        i = bisect.bisect_left(matched_vas, r['vaint'])
        found = []
        if i > 0:
            m = matched_rows[i - 1]
            d = r['vaint'] - m['vaint']
            if d <= LIMIT:
                found.append((d, 'before', m))
        if i < len(matched_rows) and matched_rows[i]['vaint'] != r['vaint']:
            m = matched_rows[i]
            d = m['vaint'] - r['vaint']
            if d <= LIMIT:
                found.append((d, 'after', m))
        for d, direction, m in found:
            pairs.append({
                'open_key': r['key'], 'open_va': r['va'], 'open_size': r['size'],
                'open_state': r['state'], 'family': r['family'],
                'matched_key': m['key'], 'matched_va': m['va'],
                'matched_size': m['size'], 'matched_state': m['state'],
                'matched_source': 'queue/matched/%s/candidate.cpp' % m['key'],
                'direction': direction, 'distance': d,
            })
    # Sort by distance, then open body size.
    pairs.sort(key=lambda p: (p['distance'], p['open_size'], int(p['open_key'], 16), p['direction']))
    within400 = set(p['open_key'] for p in pairs)
    within100 = set(p['open_key'] for p in pairs if p['distance'] <= 0x100)
    # Nearest pair per open function for the top-20 list and per-open summary.
    nearest = {}
    for p in pairs:
        k = p['open_key']
        if k not in nearest:
            nearest[k] = p
    top20 = sorted(nearest.values(), key=lambda p: (p['distance'], p['open_size'], int(p['open_key'], 16)))[:20]
    groups = collections.defaultdict(list)
    for p in pairs:
        groups[p['matched_key']].append(p)
    group_list = []
    for mk, ps in groups.items():
        ps = sorted(ps, key=lambda p: (p['distance'], p['open_size'], int(p['open_key'], 16), p['direction']))
        m = by_key[mk]
        group_list.append({
            'matched_key': mk, 'matched_va': m['va'], 'matched_size': m['size'],
            'family': m['family'], 'matched_state': m['state'],
            'source': 'queue/matched/%s/candidate.cpp' % mk,
            'neighbor_count': len(ps), 'open_count': len(set(p['open_key'] for p in ps)),
            'neighbors': ps,
        })
    group_list.sort(key=lambda g: (g['neighbors'][0]['distance'], g['matched_va']))

    # Round 17 usefulness filters, applied sequentially to the base pairs.
    f1 = [p for p in pairs if p['matched_size'] >= 64]
    f2 = [p for p in f1 if 0.5 * p['open_size'] <= p['matched_size'] <= 1.5 * p['open_size']]
    f3 = [p for p in f2 if p['distance'] <= 0x200]
    by_open = collections.defaultdict(list)
    for p in f3:
        by_open[p['open_key']].append(p)
    f4 = []
    dropped_before = 0
    for p in f3:
        if p['direction'] == 'before' and any(q['direction'] == 'after' for q in by_open[p['open_key']]):
            dropped_before += 1
            continue
        f4.append(p)
    f4.sort(key=lambda p: (p['distance'], p['open_size'], int(p['open_key'], 16), p['direction']))
    useful_top20 = list(f4[:20])

    doc = {
        'chat': '2r-dup', 'round': 16,
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'origin_main': origin_sha,
        'functions_source': 'origin/main:build/functions.json' if from_git else 'build/functions.json',
        'functions_total': len(rows),
        'matched_functions_total': len(matched_rows),
        'open_functions_total': sum(1 for r in rows if r['status'] == 'open'),
        'open_functions_skipped_by_skip_files': skipped_open,
        'limit_bytes': LIMIT,
        'pair_count_within_0x400': len(pairs),
        'open_functions_within_0x400': len(within400),
        'pair_count_within_0x100': sum(1 for p in pairs if p['distance'] <= 0x100),
        'open_functions_within_0x100': len(within100),
        'matched_groups_count': len(group_list),
        'usefulness_filter_counts': {
            'base_pairs': len(pairs),
            'matched_size_ge_64': len(f1),
            'neighbor_0.5x_to_1.5x_open_size': len(f2),
            'distance_le_0x200': len(f3),
            'prefer_after_when_both_qualify': len(f4),
            'dropped_before_pairs': dropped_before,
        },
        'useful_pairs': f4,
        'top20_useful': useful_top20,
        'top20': top20,
        'pairs': pairs,
        'matched_groups': group_list,
    }
    json.dump(doc, open(OUT_JSON, 'w', encoding='utf-8'), indent=1, ensure_ascii=False)

    lines = ['# Adjacent open functions to matched functions (Round 16)', '',
             'Generated: %s  ' % doc['generated'],
             'Origin/main: `%s`  ' % origin_sha,
             'Functions source: `%s` (%d functions, %d matched, %d open)  ' % (
                 doc['functions_source'], len(rows), len(matched_rows), doc['open_functions_total']),
             'Distance: nearest matched function before and after each open function, within 0x400 bytes. Skip-file VAs removed (%d open skipped).  ' % skipped_open,
             'Pair count within 0x400: **%d**  ' % len(pairs),
             'Open functions with a matched neighbour within 0x400: **%d**  ' % len(within400),
             'Open functions with a matched neighbour within 0x100: **%d**  ' % len(within100),
             'Pair count within 0x100: %d  ' % doc['pair_count_within_0x100'],
             'Matched groups covering open neighbours: **%d**  ' % len(group_list), '',
             '## Top 20 open functions by nearest distance, then open body size', '',
             '| # | Open VA | Open B | Nearest matched VA | Matched B | Distance | Direction | Family |',
             '|---:|---|---:|---|---:|---:|---|---|']
    for i, p in enumerate(top20, 1):
        lines.append('| %d | `%s` | %d | `%s` | %d | 0x%x (%d) | %s | %s |' % (
            i, p['open_key'], p['open_size'], p['matched_key'], p['matched_size'],
            p['distance'], p['distance'], p['direction'], p['family']))
    lines += ['', '## Round 17 usefulness filters (from the 5,902 base pairs)', '',
              '- Filter 1, matched neighbour size >= 64 B: **%d** pairs survive' % len(f1),
              '- Filter 2, matched neighbour size 0.5x to 1.5x open target size: **%d** pairs survive' % len(f2),
              '- Filter 3, distance within 0x200: **%d** pairs survive' % len(f3),
              '- Filter 4, prefer the after neighbour when both directions qualify: **%d** pairs survive (%d before pairs dropped)' % (len(f4), dropped_before), '',
              '## Top 20 useful pairs by distance, then open body size', '',
              '| # | Open VA | Open B | Neighbour VA | Neighbour B | Distance | Direction | Family |',
              '|---:|---|---:|---|---:|---:|---|---|']
    for i, p in enumerate(useful_top20, 1):
        lines.append('| %d | `%s` | %d | `%s` | %d | 0x%x (%d) | %s | %s |' % (
            i, p['open_key'], p['open_size'], p['matched_key'], p['matched_size'],
            p['distance'], p['distance'], p['direction'], p['family']))
    lines += ['', '## Matched groups with open neighbours', '']
    for g in group_list[:80]:
        lines.append('- **%s** (%s, %d B, source `%s`): %d open neighbours: %s' % (
            g['matched_key'], g['family'], g['matched_size'], g['source'], g['open_count'],
            ', '.join('%s [%s%s, %dB]' % (p['open_key'], p['direction'], '', p['open_size'])
                      for p in g['neighbors'])))
    if len(group_list) > 80:
        lines.append('- ... %d more matched groups in adjacent.json' % (len(group_list) - 80))
    lines.append('')
    open(OUT_MD, 'w', encoding='utf-8').write('\n'.join(lines))
    print('pairs', len(pairs), 'open400', len(within400), 'open100', len(within100),
          'groups', len(group_list), 'in %.1fs' % (time.time() - t0), flush=True)
    for i, p in enumerate(top20, 1):
        print(i, p['open_key'], p['open_size'], p['matched_key'], p['matched_size'],
              '0x%x' % p['distance'], p['direction'], p['family'])


if __name__ == '__main__':
    main()
