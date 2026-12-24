"""Vtable-neighbour size-gap ranking v3.

Same source runs as vtable_nbr2.  Changes:
- accept a size gap up to 40% instead of 30%;
- accept a slot when any of the two nearest matched slots in the same table
  (nearest and second-nearest by slot distance) is within 40%;
- drop functions already matched or already worked.
Writes work/scan/vtable_nbr3.json and work/scan/vtable_nbr3.md.
"""
import csv, io, json, os, subprocess, sys, time

sys.path.insert(0, 'tools')
import common  # noqa: E402

ROOT = common.ROOT
OUT_JSON = os.path.join(ROOT, 'work', 'scan', 'vtable_nbr3.json')
OUT_MD = os.path.join(ROOT, 'work', 'scan', 'vtable_nbr3.md')
BASE_JSON = os.path.join(ROOT, 'work', 'scan', 'vtable_nbr.json')
MAX_PCT = 40.0
WORKED = {
    '1409EEBF0', '140F305A0', '140453050', '140801830', '140A23630',
    '1409F6750', '1409BD8C0', '1409E3180', '1401F6960', '140B3D330',
    '141370CC0', '140A5D8A0', '140223C80', '1409E6B90', '1408B6500',
    '14136FD50', '14150DBB0', '1401BD6F0', '14012D0F0', '14080E7D0',
    '140D0FD30', '140CE3700',
    # current round targets
    '1403B72B0', '140B3BCF0', '1401BD3E0',
}


def git(*args):
    return subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True).stdout


def short9(va):
    return '%09X' % int(va, 16)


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


def read_functions():
    raw = git('show', 'origin/main:build/functions.json')
    out = {}
    for e in json.loads(raw.decode('utf-8'))['functions']:
        va, size, state = e[0], e[1], e[2]
        nm = e[3] if len(e) > 3 and e[3] != 'leaf' else ''
        out[short9(va)] = {'va': va.upper(), 'key': short9(va), 'size': size, 'state': state, 'name': nm}
    return out


def read_names():
    raw = git('show', 'origin/main:names.csv')
    out = {}
    if not raw:
        return out
    for r in csv.DictReader(io.StringIO(raw.decode('utf-8', 'replace'))):
        try:
            out[short9(r['address'])] = r
        except Exception:
            pass
    return out


def main():
    t0 = time.time()
    image_path = common.settings()['image']
    doc0 = json.load(open(BASE_JSON, encoding='utf-8'))
    origin_sha = git('rev-parse', 'origin/main').decode().strip()
    funcs = read_functions()
    names = read_names()
    matched = tree_names('matched')
    occupied = set(matched)
    for d in ('submitted', 'attempted', 'equivalent'):
        occupied |= tree_names(d)
    claimed = tree_names('claimed')
    runs = [r for r in doc0['runs'] if r.get('open_slots', 0) > 0]

    def is_matched(k):
        return k in matched

    def is_open(k):
        f = funcs.get(k)
        if not f or f['state'] in ('middleware', 'protected', 'missing', 'reconstructed'):
            return False
        return k not in occupied and k not in claimed and k not in WORKED

    def nm_for(k):
        r = names.get(k) or {}
        nm = (r.get('name') or '').strip()
        f = funcs.get(k) or {}
        if not nm or nm.startswith('sub_') or nm == 'placeholder':
            nm = f.get('name') or ''
        return nm or ('sub_0000000' + k if not k.startswith('140') else 'sub_0000000' + k)

    open_total = 0
    ranked = []
    for r in runs:
        mslots = []
        for i, s in enumerate(r['slots']):
            k = s['key']
            if is_matched(k):
                f = funcs.get(k) or {}
                mslots.append((i, k, f.get('size', s.get('size', 0)), nm_for(k)))
        if not mslots:
            continue
        for i, s in enumerate(r['slots']):
            k = s['key']
            if not is_open(k):
                continue
            open_total += 1
            f = funcs.get(k) or {}
            tsize = f.get('size', s.get('size', 0)) or s.get('size', 0)
            if not tsize:
                continue
            by_dist = sorted(mslots, key=lambda m: (abs(m[0] - i), abs((m[2] or 0) - tsize), m[0]))
            cands = []
            for rank_idx, (mi, nk, nsize, nname) in enumerate(by_dist[:2], 1):
                if not nsize:
                    continue
                gap_bytes = abs(nsize - tsize)
                gap_pct = (gap_bytes * 100.0) / float(tsize)
                cands.append((gap_pct, gap_bytes, rank_idx, mi, nk, nsize, nname))
            if not cands:
                continue
            best = min(cands, key=lambda c: (c[0], c[1], c[2]))
            if best[0] > MAX_PCT + 1e-9:
                continue
            gap_pct, gap_bytes, rank_idx, mi, nk, nsize, nname = best
            ranked.append({
                'slot': i, 'table_address': r['address_start'], 'table_end': r['address_end'],
                'section': r['section'], 'family': r['family'], 'run_rank': r.get('rank'),
                'va': f.get('va', s.get('va')), 'key': k, 'name': nm_for(k), 'size': tsize,
                'nearest_slot': mi, 'nearest_matched_va': funcs.get(nk, {}).get('va', s.get('va')),
                'nearest_matched_key': nk, 'nearest_matched_name': nname,
                'nearest_matched_size': nsize, 'matched_rank_used': rank_idx,
                'slot_distance': abs(mi - i), 'gap_bytes': gap_bytes, 'gap_pct': round(gap_pct, 4),
            })
    ranked.sort(key=lambda x: (x['gap_pct'], x['gap_bytes'], x['table_address'], x['slot']))
    for i, x in enumerate(ranked, 1):
        x['rank'] = i
    doc = {
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'origin_main': origin_sha, 'image': image_path,
        'rule': 'Same 546 source runs as vtable_nbr2. For each currently open slot, examine the two nearest matched slots in the same run by slot distance; keep it when the smallest size gap among those two is <= 40% of the target size. Drop functions already matched, occupied in queue, or worked. Rank by gap ascending.',
        'counts': {
            'source_runs': len(runs), 'open_slots_considered': open_total,
            'slots_qualified': len(ranked),
            'tables_qualified': len({x['table_address'] for x in ranked}),
            'unique_functions_qualified': len({x['key'] for x in ranked}),
            'ranked_from_second_nearest': sum(1 for x in ranked if x['matched_rank_used'] == 2),
        },
        'ranked': ranked,
    }
    json.dump(doc, open(OUT_JSON, 'w', encoding='utf-8'), indent=1)
    lines = ['# Vtable-neighbour size-gap ranking v3', '',
             'Generated: %s  ' % doc['generated'], 'Origin/main: `%s`  ' % origin_sha,
             'Rule: %s' % doc['rule'], '',
             '- open slots considered: **%d**' % open_total,
             '- slots qualified: **%d**' % len(ranked),
             '- tables qualified: **%d**' % doc['counts']['tables_qualified'],
             '- new distinct functions: **%d**' % doc['counts']['unique_functions_qualified'],
             '- qualified via second-nearest matched slot: **%d**' % doc['counts']['ranked_from_second_nearest'], '',
             '| Rank | Table address | Slot | VA | Family | Size | Matched rank used | Matched VA | Matched size | Gap % | Gap bytes |',
             '|---:|---|---:|---|---|---:|---:|---|---:|---:|---:|']
    for x in ranked:
        lines.append('| %d | %s | %d | %s | %s | %d | %d | %s | %d | %.2f | %d |' % (
            x['rank'], x['table_address'], x['slot'], x['va'], x['family'], x['size'],
            x['matched_rank_used'], x['nearest_matched_va'], x['nearest_matched_size'],
            x['gap_pct'], x['gap_bytes']))
    open(OUT_MD, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print(json.dumps(doc['counts'], indent=1))
    print('wrote', OUT_JSON, OUT_MD, 'in %.1fs' % (time.time() - t0))


if __name__ == '__main__':
    main()
