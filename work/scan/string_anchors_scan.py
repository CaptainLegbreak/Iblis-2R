"""String-anchor supply scan: open targets grouped by rare strings.

For every open target, collect its referenced printable strings. A string is
rare when it appears in at most 3 open targets and at most 3 matched functions.
Rank open targets by rare-string count, then by body size. For each open target,
list the matched functions that share a rare string, with the shared strings.

Skips functions in the released skip files (matched_neighbours_skip.txt and
string_anchors_skip.txt), queue-held functions, and known library modules (protobuf, FMOD, Botan, ICU, libvpx, NGX, bgs-sdk, FreeType,
UCRT/MSVC runtime, Granny).

Writes work/scan/string_anchors.json and work/scan/string_anchors.md.
"""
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

ROOT = common.ROOT
OUT_JSON = os.path.join(ROOT, 'work', 'scan', 'string_anchors.json')
OUT_MD = os.path.join(ROOT, 'work', 'scan', 'string_anchors.md')
CACHE = os.path.join(os.environ.get('TEMP', 'C:/Users/Capta/AppData/Local/Temp'), 'mn_cache.pkl')
MIN_SIZE = 16

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
img = common.Image(common.settings()['image'])

KNOWN_MODULE_KEYS = {
    'protobuf', 'fmod', 'botan', 'icu', 'libvpx', 'ngx', 'nvidia ngx',
    'bgs-sdk', 'freetype', 'ucrt', 'msvc runtime', 'granny',
}


def kva(va):
    return common.va_key(va)[-9:]


def key(va):
    return str(va).upper().replace('0X', '').lstrip('0')


def git(*args):
    return subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True).stdout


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


def skip_vas():
    skip = set()
    paths = [os.path.join(ROOT, 'work', 'scan', 'matched_neighbours_skip.txt'),
             os.path.join(ROOT, 'work', 'scan', 'string_anchors_skip.txt'),
             os.path.join(ROOT, 'tools', 'skip_list.txt')]
    for p in paths:
        if not os.path.exists(p):
            continue
        for line in open(p, encoding='utf-8', errors='replace'):
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            m = re.search(r'(?<![0-9A-Fa-f])14[0-9A-Fa-f]{7}(?![0-9A-Fa-f])', line)
            if m:
                skip.add(m.group(0).upper())
    try:
        s = open(os.path.join(ROOT, 'work', 'scan', 'round_twins_wide4_scan.py'), encoding='utf-8').read()
        m = re.search(r'DO_NOT_TOUCH = \{(.*?)\n\}', s, re.S)
        if m:
            for a in re.findall(r"'([0-9A-Fa-f]{8,9})'", m.group(1)):
                skip.add(a.upper())
    except Exception:
        pass
    return skip


def printable(data):
    if len(data) < 4:
        return None
    end = data.find(b'\0')
    if end < 4:
        return None
    s = data[:end]
    if len(s) > 300:
        return None
    good = sum(1 for c in s if 32 <= c < 127 or c in (9, 10, 13))
    if good * 10 < len(s) * 9:
        return None
    return s


def decode(va, size):
    try:
        data = img.read(int(va, 16) - common.BASE, size)
        ins = list(md.disasm(data, int(va, 16)))
    except Exception:
        return None
    return ins or None


def strings_of(va, size):
    ins = decode(va, size)
    if not ins:
        return set()
    out = set()
    for i in ins:
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_MEM:
                base = i.reg_name(op.mem.base) if op.mem.base else ''
                seg = i.reg_name(op.mem.segment) if op.mem.segment else ''
                if base in ('rsp', 'rbp') or seg in ('gs', 'fs'):
                    continue
                if base == 'rip':
                    tgt = (i.address + i.size + op.mem.disp) & 0xffffffffffffffff
                    if common.BASE <= tgt < common.BASE + 0x2000000:
                        try:
                            b = printable(img.read(tgt - common.BASE, 300))
                            if b is not None:
                                out.add(tgt)
                        except Exception:
                            pass
    return out


def known_module(k, module):
    mod = (module.get(k) or '').strip()
    if mod and mod.lower() in KNOWN_MODULE_KEYS:
        return mod
    if mod and any(x in mod.lower() for x in ('protobuf', 'fmod', 'botan', 'icu', 'libvpx', 'ngx', 'bgs-sdk', 'freetype', 'ucrt')):
        return mod
    iv = int(k, 16)
    if 0x140900000 <= iv < 0x140A00000:
        return 'FreeType (0x1409 block)'
    return None


def esc_md(s):
    return s.replace('\\', '\\\\').replace('|', '\\|').replace('\r', '\\r').replace('\n', '\\n')


def main():
    t0 = time.time()
    fns = read_functions()
    module = read_modules()
    matched_tree = tree_names('matched')
    held = set()
    for d in ('attempted', 'submitted', 'claimed', 'untried', 'equivalent'):
        held |= tree_names(d)
    skip = skip_vas()
    origin_sha = git('rev-parse', 'origin/main').decode().strip()

    state, size, name = {}, {}, {}
    open_all, matched_all = [], []
    for e in fns:
        va, sz, st = e[0], e[1], e[2]
        k = kva(va)
        state[k] = st
        size[k] = sz
        name[k] = e[3] if len(e) > 3 and e[3] != 'leaf' else None
        if st in ('middleware', 'protected', 'missing'):
            continue
        if sz < MIN_SIZE:
            continue
        if k in matched_tree:
            matched_all.append(k)
        else:
            if k in held or k in skip:
                continue
            open_all.append(k)
    print('origin %s open_all %d matched_all %d skip %d' % (origin_sha[:10], len(open_all), len(matched_all), len(skip)), flush=True)

    old = {}
    old_size = {}
    try:
        cd = pickle.load(open(CACHE, 'rb'))
        old = cd.get('feats', {})
        old_size = cd.get('size', {})
        print('cache feats %d' % len(old), flush=True)
    except Exception:
        pass

    # string values by VA
    val_cache = {}

    def vals_for(k, va, sz):
        key_cache = (k, sz)
        if key_cache in val_cache:
            return val_cache[key_cache]
        if k in old and old_size.get(k) == sz:
            addrs = old[k].get('strings', set())
        else:
            addrs = strings_of(va, sz)
        vals = set()
        for a in addrs:
            if a not in val_cache:
                try:
                    b = printable(img.read(a - common.BASE, 300))
                    if b is not None:
                        val_cache[a] = b.decode('utf-8', 'replace')
                    else:
                        val_cache[a] = None
                except Exception:
                    val_cache[a] = None
            v = val_cache[a]
            if v is not None:
                vals.add(v)
        val_cache[key_cache] = vals
        return vals

    strings_by_fn = {}
    open_freq = collections.Counter()
    matched_freq = collections.Counter()
    for k in matched_all:
        vals = vals_for(k, '0x' + k.rjust(16, '0'), size[k])
        strings_by_fn[k] = vals
        for v in vals:
            matched_freq[v] += 1
        if len(strings_by_fn) % 5000 == 0:
            print('matched strings %d in %.1fs' % (len(strings_by_fn), time.time() - t0), flush=True)
    for k in open_all:
        vals = vals_for(k, '0x' + k.rjust(16, '0'), size[k])
        strings_by_fn[k] = vals
        for v in vals:
            open_freq[v] += 1
    print('strings extracted in %.1fs; distinct matched %d open %d' % (time.time() - t0, len(matched_freq), len(open_freq)), flush=True)

    rare_set = {v for v in open_freq if open_freq[v] <= 3 and matched_freq[v] <= 3}
    print('rare strings %d' % len(rare_set), flush=True)
    inv_matched = collections.defaultdict(list)
    for mk in matched_all:
        if known_module(mk, module):
            continue
        for v in strings_by_fn.get(mk, set()):
            if v in rare_set:
                inv_matched[v].append(mk)

    anchors = []
    known_skipped = 0
    skip_skipped = 0
    no_rare_skipped = 0
    with_matches = 0
    for k in open_all:
        km = known_module(k, module)
        if km:
            known_skipped += 1
            continue
        vals = strings_by_fn.get(k, set())
        rares = sorted(v for v in vals if v in rare_set)
        if not rares:
            no_rare_skipped += 1
            continue
        if not rares:
            skip_skipped += 1
            continue
        rares.sort(key=lambda v: (matched_freq[v], open_freq[v], v))
        rare_lookup = set(rares)
        shared_by_mk = collections.defaultdict(list)
        for v in rares:
            for mk in inv_matched.get(v, []):
                shared_by_mk[mk].append(v)
        matches = []
        for mk, shared in shared_by_mk.items():
            shared = sorted(set(shared))
            matches.append({
                    'matched': '0x' + mk.rjust(16, '0'),
                    'matched_key': mk,
                    'matched_size': size[mk],
                    'matched_state': state.get(mk),
                    'matched_module': module.get(mk),
                    'matched_name': name.get(mk),
                    'shared_rare_strings': shared,
                'shared_rare_count': len(shared),
            })
        matches.sort(key=lambda m: (-m['shared_rare_count'], m['matched_size'], int(m['matched_key'], 16)))
        if matches:
            with_matches += 1
        anchors.append({
            'open': '0x' + k.rjust(16, '0'),
            'open_key': k,
            'open_size': size[k],
            'open_state': state.get(k),
            'open_module': module.get(k),
            'open_name': name.get(k),
            'rare_string_count': len(rares),
            'rare_strings': [{
                'string': v,
                'open_count': open_freq[v],
                'matched_count': matched_freq[v],
            } for v in rares],
            'matches': matches,
            'match_count': len(matches),
        })
    anchors.sort(key=lambda a: (-a['rare_string_count'], a['open_size'], int(a['open_key'], 16)))
    for i, a in enumerate(anchors, 1):
        a['rank'] = i

    doc = {
        'chat': '2r-mn',
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'origin_main': origin_sha,
        'rule': 'open targets = state not middleware/protected/missing, size >= 16, not in origin queue matched/attempted/submitted/claimed/untried/equivalent, not in work/scan/matched_neighbours_skip.txt, work/scan/string_anchors_skip.txt, tools/skip_list.txt or wide4 DO_NOT_TOUCH. Rare string = referenced printable string appearing in <= 3 open targets and <= 3 matched functions (queue/matched, state not middleware/protected/missing, size >= 16). Matched candidates exclude known modules. Rank: rare-string count descending, then open body size ascending.',
        'known_modules': ['protobuf', 'FMOD', 'Botan', 'ICU', 'libvpx', 'NGX/NVIDIA NGX', 'bgs-sdk', 'FreeType (0x1409 block)', 'UCRT/MSVC runtime', 'Granny'],
        'counts': {
            'open_functions_total': len(open_all),
            'matched_functions_total': len(matched_all),
            'rare_strings': len(rare_set),
            'open_targets_with_rare_strings': len(anchors),
            'open_targets_with_shared_rare_match': with_matches,
            'open_targets_skipped_known_module': known_skipped,
            'open_targets_skipped_no_rare_string': no_rare_skipped,
        },
        'anchors': anchors,
    }
    json.dump(doc, open(OUT_JSON, 'w', encoding='utf-8'), indent=1, ensure_ascii=False)

    top = anchors[:20]
    lines = ['# String-anchor supply scan', '',
             'Generated: %s  ' % doc['generated'],
             'Origin/main: `%s`  ' % origin_sha,
             'Rule: %s' % doc['rule'], '',
             '- open functions analysed: %d' % len(open_all),
             '- matched functions analysed: %d' % len(matched_all),
             '- rare strings: %d' % len(rare_set),
             '- open targets carrying rare strings: **%d**' % len(anchors),
             '- open targets with at least one matched function sharing a rare string: **%d**' % with_matches,
             '- open targets skipped as known modules: %d' % known_skipped,
             '- open targets skipped with no rare string: %d' % no_rare_skipped, '',
             '## Top 20 open targets', '',
             '| Rank | Open VA | Size | Rare strings | Matched sharing | Matched count | Rare strings (open/matched counts) |',
             '|---:|---|---:|---:|---:|---:|---|']
    for a in top:
        rs = '; '.join('%s [%d/%d]' % (esc_md(r['string']), r['open_count'], r['matched_count']) for r in a['rare_strings'][:8])
        if len(a['rare_strings']) > 8:
            rs += '; ... (+%d)' % (len(a['rare_strings']) - 8)
        lines.append('| %d | 0x%s | %d | %d | %d | %d | %s |' % (
            a['rank'], a['open'][2:], a['open_size'], a['rare_string_count'],
            sum(1 for m in a['matches'] if m['shared_rare_count']), len(a['matches']), rs))
    lines.append('')
    lines.append('## Top 20 match details')
    lines.append('')
    for a in top:
        lines.append('### %d. 0x%s (%d B, %d rare strings)' % (a['rank'], a['open'][2:], a['open_size'], a['rare_string_count']))
        lines.append('')
        if not a['matches']:
            lines.append('No matched function shares a rare string.')
            lines.append('')
            continue
        for m in a['matches'][:20]:
            lines.append('- 0x%s (%d B): %s' % (
                m['matched'][2:], m['matched_size'],
                '; '.join('`%s`' % esc_md(v) for v in m['shared_rare_strings'])))
        if len(a['matches']) > 20:
            lines.append('- ... %d more matches in JSON' % (len(a['matches']) - 20))
        lines.append('')
    open(OUT_MD, 'w', encoding='utf-8').write('\n'.join(lines))
    print('anchors', len(anchors), 'with_matches', with_matches, 'rare', len(rare_set), 'wrote', OUT_JSON, OUT_MD, flush=True)
    for a in anchors[:20]:
        print('%2d O 0x%s size %d rare %d matches %d first=%s' % (
            a['rank'], a['open'][2:], a['open_size'], a['rare_string_count'], len(a['matches']),
            a['rare_strings'][0]['string'][:60] if a['rare_strings'] else ''), flush=True)


if __name__ == '__main__':
    main()
