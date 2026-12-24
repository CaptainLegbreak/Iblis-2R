"""Rank open vtable-neighbour slots by size gap to the nearest matched slot.

Uses the 546 kept runs from work/scan/vtable_nbr.json that had at least one
open slot, refreshes matched/open/occupied state from origin/main, and keeps
open slots whose nearest matched slot in the same run is within 30% of the
target size.  Writes work/scan/vtable_nbr2.json and work/scan/vtable_nbr2.md.
"""
import csv
import io
import json
import os
import stat
import subprocess
import sys
import time

sys.path.insert(0, 'tools')
import common  # noqa: E402

ROOT = common.ROOT
OUT_JSON = os.path.join(ROOT, 'work', 'scan', 'vtable_nbr2.json')
OUT_MD = os.path.join(ROOT, 'work', 'scan', 'vtable_nbr2.md')
BASE_JSON = os.path.join(ROOT, 'work', 'scan', 'vtable_nbr.json')
MAX_PCT = 30.0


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
        out[short9(va)] = {
            'va': va.upper(), 'key': short9(va), 'size': size,
            'state': state, 'name': nm,
        }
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
        if not f:
            return False
        if f['state'] in ('middleware', 'protected', 'missing', 'reconstructed'):
            return False
        return k not in occupied and k not in claimed

    def nm_for(k):
        r = names.get(k) or {}
        nm = (r.get('name') or '').strip()
        f = funcs.get(k) or {}
        if not nm or nm.startswith('sub_') or nm == 'placeholder':
            nm = f.get('name') or ''
        return nm or ('sub_0000000' + k if not k.startswith('140') else 'sub_0000000' + k)

    slots_total = 0
    open_total = 0
    tables_with_open = 0
    ranked = []
    for r in runs:
        open_here = False
        # current matched slots in this run with their sizes
        mslots = []
        for i, s in enumerate(r['slots']):
            k = s['key']
            if is_matched(k):
                f = funcs.get(k) or {}
                sz = f.get('size', s.get('size', 0))
                mslots.append((i, k, sz, nm_for(k)))
        if not mslots:
            continue
        for i, s in enumerate(r['slots']):
            slots_total += 1
            k = s['key']
            if not is_open(k):
                continue
            open_here = True
            open_total += 1
            f = funcs.get(k) or {}
            tsize = f.get('size', s.get('size', 0)) or s.get('size', 0)
            # nearest matched slot in slot index; ties choose the closest size
            near = sorted(mslots, key=lambda m: (abs(m[0] - i), abs((m[2] or 0) - tsize), m[0]))
            mi, nk, nsize, nname = near[0]
            if not tsize or not nsize:
                continue
            gap_bytes = abs(nsize - tsize)
            gap_pct = (gap_bytes * 100.0) / float(tsize)
            if gap_pct > MAX_PCT + 1e-9:
                continue
            ranked.append({
                'slot': i,
                'table_address': r['address_start'],
                'table_end': r['address_end'],
                'section': r['section'],
                'family': r['family'],
                'run_rank': r.get('rank'),
                'va': f.get('va', s.get('va')),
                'key': k,
                'name': nm_for(k),
                'size': tsize,
                'nearest_slot': mi,
                'nearest_matched_va': funcs.get(nk, {}).get('va', s.get('va')),
                'nearest_matched_key': nk,
                'nearest_matched_name': nname,
                'nearest_matched_size': nsize,
                'slot_distance': abs(mi - i),
                'gap_bytes': gap_bytes,
                'gap_pct': round(gap_pct, 4),
            })
        if open_here:
            tables_with_open += 1

    ranked.sort(key=lambda x: (x['gap_pct'], x['gap_bytes'], x['table_address'], x['slot']))
    for i, x in enumerate(ranked, 1):
        x['rank'] = i

    tables_qualified = len({x['table_address'] for x in ranked})
    doc = {
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'origin_main': origin_sha,
        'image': image_path,
        'rule': 'Take the 546 kept runs from work/scan/vtable_nbr.json with at least one open slot. Refresh origin/main matched/occupied state. For each currently open slot, find the nearest matched slot in the same run (slot distance; tie: closest size) and compute gap = abs(matched_size - target_size) / target_size * 100. Keep slots with gap <= 30%, rank by gap ascending.',
        'counts': {
            'source_runs': len(runs),
            'tables_with_open_slots': tables_with_open,
            'slots_in_source_runs': slots_total,
            'open_slots': open_total,
            'slots_over_30pct': open_total - len(ranked),
            'slots_qualified': len(ranked),
            'tables_qualified': tables_qualified,
            'unique_functions_qualified': len({x['key'] for x in ranked}),
        },
        'ranked': ranked,
    }
    json.dump(doc, open(OUT_JSON, 'w', encoding='utf-8'), indent=1)

    lines = ['# Vtable-neighbour size-gap ranking', '',
             'Generated: %s  ' % doc['generated'],
             'Origin/main: `%s`  ' % origin_sha,
             'Rule: %s' % doc['rule'], '',
             '- source runs (546 tables with open slots): **%d**' % len(runs),
             '- tables with currently open slots: **%d**' % tables_with_open,
             '- open slots evaluated: **%d**' % open_total,
             '- slots over 30%% gap: **%d**' % (open_total - len(ranked)),
             '- slots qualified (gap <= 30%%): **%d**' % len(ranked),
             '- tables with a qualified slot: **%d**' % tables_qualified,
             '- unique qualified functions: **%d**' % len({x['key'] for x in ranked}), '',
             '## Ranked list (best size match first)', '',
             '| Rank | Table address | Slot | VA | Family | Size | Nearest matched slot | Matched VA | Matched size | Gap % | Gap bytes |',
             '|---:|---|---:|---|---|---:|---:|---|---:|---:|---:|']
    for x in ranked:
        lines.append('| %d | %s | %d | %s | %s | %d | %d | %s | %d | %.2f | %d |' % (
            x['rank'], x['table_address'], x['slot'], x['va'], x['family'], x['size'],
            x['nearest_slot'], x['nearest_matched_va'], x['nearest_matched_size'],
            x['gap_pct'], x['gap_bytes']))
    open(OUT_MD, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print(json.dumps(doc['counts'], indent=1))
    print('wrote', OUT_JSON, OUT_MD, 'in %.1fs' % (time.time() - t0))


if __name__ == '__main__':
    main()
