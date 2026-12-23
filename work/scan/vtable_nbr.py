"""Vtable-neighbour supply scan.

Find 8-byte aligned qwords in the image data sections that point at known
functions.  Group consecutive qwords into runs; keep runs of 3 or more slots
that contain at least one matched function (a function with a folder in
origin/main queue/matched).

Each run lists its slots in order: VA, name for a matched function, or OPEN
with the build/functions.json state for an open function.  Runs are tagged
with the module family from names.csv (protobuf, FMOD, Botan, ICU, libvpx,
NGX, bgs-sdk, Granny, UCRT/MSVC runtime, FreeType) and tagged middleware runs
are skipped.  The source state from origin/main build/functions.json is also
recorded for every slot and summarised per run.

Writes work/scan/vtable_nbr.json and work/scan/vtable_nbr.md.
"""
import collections
import csv
import io
import json
import os
import stat
import struct
import subprocess
import sys
import time

sys.path.insert(0, 'tools')
import common  # noqa: E402

ROOT = common.ROOT
OUT_JSON = os.path.join(ROOT, 'work', 'scan', 'vtable_nbr.json')
OUT_MD = os.path.join(ROOT, 'work', 'scan', 'vtable_nbr.md')
DATA_SECTIONS = ('.rdata', '.data', '.rodata', '_RDATA')
DUMP_BASE = 0x7FF62C4C0000  # pointer base in the decoded image (tools/vdtor_port.py, tools/pbgen.py)
KNOWN_MODULE_KEYS = {
    'protobuf', 'fmod', 'botan', 'icu', 'libvpx', 'ngx', 'nvidia ngx',
    'bgs-sdk', 'freetype', 'ucrt', 'msvc runtime', 'granny',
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
    return json.loads(raw.decode('utf-8'))['functions']


def read_names():
    raw = git('show', 'origin/main:names.csv')
    out = {}
    if not raw:
        return out
    text = raw.decode('utf-8', 'replace')
    for r in csv.DictReader(io.StringIO(text)):
        try:
            k = short9(r['address'])
        except Exception:
            continue
        out[k] = r
    return out


def is_middleware_family(mod):
    if not mod:
        return False
    m = mod.strip().lower()
    if m in KNOWN_MODULE_KEYS:
        return True
    return any(x in m for x in ('protobuf', 'fmod', 'botan', 'icu', 'libvpx', 'ngx', 'bgs-sdk', 'freetype', 'ucrt', 'msvc'))


def display_name(k, func_info, names):
    r = names.get(k)
    nm = ''
    if r:
        nm = (r.get('name') or '').strip()
    if not nm or nm.startswith('sub_') or nm == 'placeholder':
        nm = func_info.get('name') or ''
    if not nm or nm in ('leaf', 'placeholder'):
        nm = 'sub_0000000' + k if not k.startswith('140') else 'sub_0000000' + k
    return nm


def main():
    t0 = time.time()
    image_path = common.settings()['image']
    img = common.Image(image_path)
    fns = read_functions()
    names = read_names()
    matched_tree = tree_names('matched')
    origin_sha = git('rev-parse', 'origin/main').decode().strip()

    func_map = {}
    for e in fns:
        va, size, state = e[0], e[1], e[2]
        k = short9(va)
        nm = e[3] if len(e) > 3 and e[3] != 'leaf' else ''
        func_map[int(va, 16)] = {
            'va': va.upper(), 'key': k, 'size': size, 'state': state,
            'name': nm, 'matched': k in matched_tree,
        }

    # Scan 8-byte aligned qwords in the data sections.
    slot_hits = []
    section_bytes = {}
    for name, va, vs, rp, rs in img.secs:
        if name not in DATA_SECTIONS:
            continue
        data = img.d[rp:rp + rs]
        section_bytes[name] = (common.BASE + va, data)
        start = (-va) % 8
        for off in range(start, len(data) - 7, 8):
            q = struct.unpack_from('<Q', data, off)[0]
            target = q - DUMP_BASE
            if target < common.BASE:
                target = q
            info = func_map.get(target)
            if info is None:
                continue
            loc = common.BASE + va + off
            slot_hits.append((loc, name, int(info['va'], 16)))

    slot_hits.sort()
    print('data qwords pointing at functions: %d in %.1fs' % (len(slot_hits), time.time() - t0), flush=True)

    # Group into runs of consecutive 8-byte slots, same section.
    runs = []
    cur = []
    prev_loc = None
    prev_sec = None
    for loc, sec, tgt in slot_hits:
        if cur and sec == prev_sec and loc == prev_loc + 8:
            cur.append((loc, sec, tgt))
        else:
            if cur:
                runs.append(cur)
            cur = [(loc, sec, tgt)]
        prev_loc, prev_sec = loc, sec
    if cur:
        runs.append(cur)

    def classify(tgt):
        f = func_map[tgt]
        k = f['key']
        if f['matched']:
            return 'matched'
        if f['state'] in ('middleware', 'protected', 'missing'):
            return f['state']
        return 'open'

    def make_slot(loc, sec, tgt):
        f = func_map[tgt]
        kind = classify(tgt)
        nm = display_name(f['key'], f, names)
        mod = (names.get(f['key']) or {}).get('module') or ''
        return {
            'address': '0x%016X' % loc,
            'va': f['va'],
            'key': f['key'],
            'kind': kind,
            'open': kind == 'open',
            'state': f['state'],
            'size': f['size'],
            'name': nm if kind == 'matched' or (nm and not nm.startswith('sub_')) else ('OPEN' if kind == 'open' else nm),
            'module': mod,
            'section': sec,
        }

    kept = []
    skipped_runs = 0
    total_runs = 0
    for raw_run in runs:
        if len(raw_run) < 3:
            continue
        slots = [make_slot(loc, sec, tgt) for loc, sec, tgt in raw_run]
        if not any(s['kind'] == 'matched' for s in slots):
            continue
        total_runs += 1
        mods = collections.Counter(s['module'] for s in slots if s['module'])
        states = collections.Counter(s['state'] for s in slots)
        family = mods.most_common(1)[0][0] if mods else 'Game/unknown'
        # Tag run by module family, and note the build/functions.json state mix.
        skip = is_middleware_family(family) or states.most_common(1)[0][0] == 'middleware'
        open_slots = [s for s in slots if s['kind'] == 'open']
        open_near = 0
        for i, s in enumerate(slots):
            if s['kind'] != 'open':
                continue
            if (i > 0 and slots[i - 1]['kind'] == 'matched') or \
               (i + 1 < len(slots) and slots[i + 1]['kind'] == 'matched'):
                open_near += 1
        if skip:
            skipped_runs += 1
            continue
        run = {
            'address_start': slots[0]['address'],
            'address_end': slots[-1]['address'],
            'section': slots[0]['section'],
            'family': family,
            'states': dict(states),
            'slot_count': len(slots),
            'matched_slots': sum(1 for s in slots if s['kind'] == 'matched'),
            'open_slots': len(open_slots),
            'open_near_matched': open_near,
            'open_keys': [s['key'] for s in open_slots],
            'slots': slots,
        }
        kept.append(run)

    kept.sort(key=lambda r: (-r['open_near_matched'], -r['open_slots'], r['address_start']))
    for i, r in enumerate(kept, 1):
        r['rank'] = i

    open_covered = set()
    for r in kept:
        open_covered.update(r['open_keys'])
    runs_with_open = sum(1 for r in kept if r['open_slots'] > 0)

    doc = {
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'origin_main': origin_sha,
        'image': image_path,
        'rule': '8-byte aligned qwords in data sections (.rdata, .data, .rodata, _RDATA) that point at a root function in origin/main build/functions.json; consecutive locations 8 bytes apart in one section are one run; keep runs of >= 3 slots with >= 1 matched slot (folder in origin/main queue/matched); open = not matched and state not middleware/protected/missing; skip runs whose module family is a known middleware family or whose majority state is middleware.',
        'known_middleware_families': sorted(KNOWN_MODULE_KEYS),
        'counts': {
            'function_qword_hits': len(slot_hits),
            'raw_runs_all_lengths': len(runs),
            'runs_found_anchored_len3': total_runs,
            'runs_skipped_middleware': skipped_runs,
            'runs_kept': len(kept),
            'runs_with_open_slot': runs_with_open,
            'open_functions_covered': len(open_covered),
        },
        'open_functions_covered': ['0x' + k.rjust(16, '0') for k in sorted(open_covered)],
        'runs': kept,
    }
    json.dump(doc, open(OUT_JSON, 'w', encoding='utf-8'), indent=1)

    lines = ['# Vtable-neighbour supply scan', '',
             'Generated: %s  ' % doc['generated'],
             'Origin/main: `%s`  ' % origin_sha,
             'Rule: %s' % doc['rule'], '',
             '- 8-byte aligned data qwords pointing at functions: %d' % len(slot_hits),
             '- ranked runs of 3+ slots with a matched slot: **%d**' % total_runs,
             '- middleware-family runs skipped: %d' % skipped_runs,
             '- runs kept: %d' % len(kept),
             '- kept runs with at least one open slot: **%d**' % runs_with_open,
             '- unique open functions covered: **%d**' % len(open_covered), '',
             'Family tag: the names.csv module of the run (or Game/unknown). The per-run state counts come from build/functions.json. OPEN slots are open game targets; matched slots show their name.', '',
             '## Top 30 runs by open slots next to matched slots', '',
             '| Rank | Start address | Section | Family | Slots | Matched | Open | Open next to matched | Open VAs |',
             '|---:|---|---|---|---:|---:|---:|---:|---|']
    for r in kept[:30]:
        open_vas = ', '.join(s['va'][2:] for s in r['slots'] if s['kind'] == 'open')
        lines.append('| %d | %s | %s | %s | %d | %d | %d | %d | %s |' % (
            r['rank'], r['address_start'], r['section'], r['family'], r['slot_count'],
            r['matched_slots'], r['open_slots'], r['open_near_matched'], open_vas))
    lines.append('')
    lines.append('## Top 30 run slot details')
    lines.append('')
    for r in kept[:30]:
        lines.append('### %d. %s (%s, family %s, %d slots, %d open)' % (
            r['rank'], r['address_start'], r['section'], r['family'], r['slot_count'], r['open_slots']))
        lines.append('')
        lines.append('| Slot | VA | Status | Name | State | Size |')
        lines.append('|---:|---|---|---|---|---:|')
        for i, s in enumerate(r['slots']):
            status = 'matched' if s['kind'] == 'matched' else ('OPEN' if s['kind'] == 'open' else s['kind'])
            lines.append('| %d | 0x%s | %s | %s | %s | %d |' % (
                i, s['va'][2:], status, s['name'], s['state'], s['size']))
        lines.append('')
    open(OUT_MD, 'w', encoding='utf-8').write('\n'.join(lines))
    print('runs found %d skipped %d kept %d with_open %d open_covered %d' % (
        total_runs, skipped_runs, len(kept), runs_with_open, len(open_covered)), flush=True)
    for r in kept[:30]:
        print('%2d %s %s slots %d open %d near %d family %s' % (
            r['rank'], r['address_start'], r['section'], r['slot_count'], r['open_slots'],
            r['open_near_matched'], r['family']), flush=True)


if __name__ == '__main__':
    main()
