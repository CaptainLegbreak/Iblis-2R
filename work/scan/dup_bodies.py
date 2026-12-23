"""Find exact duplicate function bodies in build/functions.json.

Reads every root function in origin/main build/functions.json (falling back to
the local file), reads its bytes from the game image, and normalises them:

  * blank every 4-byte direct call/jump/conditional-jump target;
  * blank every 4-byte RIP-relative displacement;
  * blank every 8-byte or 4-byte absolute address that points into the image
    (absolute address relocations and known-address immediates);
  * ignore leading padding (nop/int3/zero bytes) and the epilogue (trailing
    padding and the final ret instruction).

Identical normalised bodies form groups. Groups are ordered: mixed open+matched
first, then open-only, then matched-only; groups with only other queue states
are kept in JSON but not in the three requested classes.

If the exact normalised rule finds no groups, the script relaxes in this order:
  1. same original size and same instruction count;
  2. same original size only.
The rule that produced the groups is recorded in JSON and MD.

Writes work/scan/dup_bodies.json and work/scan/dup_bodies.md.
"""
import collections
import csv
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import time

sys.path.insert(0, 'tools')
import common  # noqa: E402
import capstone  # noqa: E402
from capstone import x86  # noqa: E402

ROOT = common.ROOT
OUT_JSON = os.path.join(ROOT, 'work', 'scan', 'dup_bodies.json')
OUT_MD = os.path.join(ROOT, 'work', 'scan', 'dup_bodies.md')
TOP = common.BASE + 0x2000000

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
img = common.Image(common.settings()['image'])


def git(*args):
    return subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True).stdout


def kva(va):
    return common.va_key(va)[-9:].upper()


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


def padding_ins(ins):
    if ins.mnemonic in ('nop', 'int3'):
        return True
    return bool(ins.bytes) and all(c in (0x00, 0x90, 0xcc) for c in ins.bytes)


def normalise(va, size):
    """Return (normalised bytes, instruction count) or None on read/decode error."""
    code = img.read(va - common.BASE, size)
    ins = list(md.disasm(code, va))
    if not ins:
        return None
    # Drop leading padding instructions.
    lo = 0
    while lo < len(ins) and padding_ins(ins[lo]):
        lo += 1
    # Drop trailing padding after the last ret, then the final ret itself (epilogue).
    hi = len(ins)
    while hi > lo and padding_ins(ins[hi - 1]):
        hi -= 1
    last_ret = None
    for i in range(hi - 1, lo - 1, -1):
        if ins[i].mnemonic in ('ret', 'retn', 'retf'):
            last_ret = i
            break
    if last_ret is not None:
        hi = last_ret
    body = ins[lo:hi]
    if not body:
        return None
    out = bytearray()
    count = 0
    for ins in body:
        b = bytearray(ins.bytes)
        is_branch = ins.mnemonic == 'call' or ins.mnemonic == 'jmp' or ins.mnemonic.startswith('j')
        if is_branch and ins.imm_size == 4 and len(b) >= ins.imm_offset + 4:
            b[ins.imm_offset:ins.imm_offset + 4] = bytes(4)
        for op in ins.operands:
            if op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP and ins.disp_size == 4:
                b[ins.disp_offset:ins.disp_offset + 4] = bytes(4)
        out += b
        count += 1
    # Blank absolute image addresses anywhere in the normalised bytes.
    # 8-byte addresses first (movabs), then 4-byte immediate addresses.
    n = len(out)
    for off in range(0, max(0, n - 7)):
        v = struct.unpack_from('<Q', out, off)[0]
        if common.BASE <= v < TOP:
            out[off:off + 8] = bytes(8)
    for off in range(0, max(0, n - 3)):
        v = struct.unpack_from('<I', out, off)[0]
        if common.BASE <= v < TOP:
            out[off:off + 4] = bytes(4)
    return bytes(out), count


def family_member(state, module, key):
    if module:
        return module
    if key.startswith('1409'):
        return 'freetype_1409'
    if state in ('unattributed', 'named_unfiled'):
        return 'game'
    return state or 'unknown'


def status_member(key, state, matched, held, queue_of):
    if key in matched:
        return 'matched'
    if state in ('middleware', 'protected', 'missing'):
        return 'other'
    if key not in held:
        return 'open'
    return 'other'


def make_group(gid, members, rule, sizes):
    cnt = collections.Counter(m['status'] for m in members)
    op, ma = cnt.get('open', 0), cnt.get('matched', 0)
    if op and ma:
        cat = 'mixed'
    elif op and not ma:
        cat = 'open_only'
    elif ma and not op:
        cat = 'matched_only'
    else:
        cat = 'other_only'
    tags = sorted(set(m['family'] for m in members))
    return {
        'id': gid,
        'category': cat,
        'rule': rule,
        'size': max(sizes) if len(set(sizes)) == 1 else '%d-%d' % (min(sizes), max(sizes)),
        'member_count': len(members),
        'open_count': op,
        'matched_count': ma,
        'other_count': cnt.get('other', 0),
        'family_tag': '+'.join(tags),
        'members': members,
    }


def main():
    t0 = time.time()
    fns, from_git = read_functions()
    origin_sha = git('rev-parse', 'origin/main').decode().strip()
    modules = read_modules()
    matched = tree_names('matched')
    queues = {q: tree_names(q) for q in ('matched', 'attempted', 'submitted', 'claimed', 'untried', 'equivalent')}
    held = set().union(*queues.values())
    queue_of = {}
    for q, ks in queues.items():
        for k in ks:
            queue_of.setdefault(k, []).append(q)

    rows = []
    for e in fns:
        va, sz, st = e[0], e[1], e[2]
        k = kva(va)
        module = modules.get(k)
        rows.append({
            'key': k,
            'va': va,
            'size': sz,
            'state': st,
            'module': module,
            'status': status_member(k, st, matched, held, queue_of),
            'family': family_member(st, module, k),
            'queue': queue_of.get(k, []),
        })

    print('functions', len(rows), 'origin', origin_sha[:10], 'source', 'origin' if from_git else 'local', flush=True)
    info = {}
    skipped = []
    for idx, r in enumerate(rows):
        try:
            norm = normalise(int(r['va'], 16), r['size'])
        except Exception as exc:
            norm = None
            skipped.append({'va': r['va'], 'reason': str(exc)[:120]})
        if norm is None:
            r['norm'] = None
            r['nins'] = 0
            if not any(s['va'] == r['va'] for s in skipped):
                skipped.append({'va': r['va'], 'reason': 'no decoded body'})
        else:
            r['norm'], r['nins'] = norm
            info[r['key']] = norm
        if (idx + 1) % 10000 == 0:
            print('normalised %d/%d in %.1fs' % (idx + 1, len(rows), time.time() - t0), flush=True)

    by_key = {r['key']: r for r in rows}

    def member_json(r):
        return {
            'va': r['va'], 'key': r['key'], 'size': r['size'], 'state': r['state'],
            'status': r['status'], 'module': r['module'], 'family': r['family'],
            'queue': r['queue'], 'nins': r['nins'],
        }

    def build_groups(keyfunc, rule):
        buckets = collections.defaultdict(list)
        for r in rows:
            k = keyfunc(r)
            if k is None:
                continue
            buckets[k].append(r)
        groups = []
        for key, mem in buckets.items():
            if len(mem) < 2:
                continue
            mem = sorted(mem, key=lambda r: (int(r['va'], 16)))
            groups.append((key, mem))
        return groups

    groups = []
    rule_used = None
    for rule, keyfunc in [
        ('normalised_bytes_exact', lambda r: hashlib.sha1(r['norm']).hexdigest() if r.get('norm') is not None else None),
        ('same_size_and_instruction_count', lambda r: (r['size'], r['nins']) if r.get('norm') is not None else None),
        ('same_size_only', lambda r: r['size'] if r.get('norm') is not None else None),
    ]:
        raw_groups = build_groups(keyfunc, rule)
        if raw_groups:
            rule_used = rule
            for i, (key, mem) in enumerate(raw_groups, 1):
                groups.append(make_group('g%04d' % i, [member_json(r) for r in mem], rule, [r['size'] for r in mem]))
            break
        print('rule %s found no groups; relaxing' % rule, flush=True)

    order_cat = {'mixed': 0, 'open_only': 1, 'matched_only': 2, 'other_only': 3}
    groups.sort(key=lambda g: (order_cat[g['category']], -g['member_count'], -g['open_count'],
                               int(g['members'][0]['key'], 16)))
    counts = collections.Counter(g['category'] for g in groups)
    open_covered = set()
    matched_covered = set()
    for g in groups:
        for m in g['members']:
            if m['status'] == 'open':
                open_covered.add(m['key'])
            elif m['status'] == 'matched':
                matched_covered.add(m['key'])
    covered_open_by_cat = collections.Counter()
    for g in groups:
        if g['category'] in ('mixed', 'open_only'):
            for m in g['members']:
                if m['status'] == 'open':
                    covered_open_by_cat[g['category']] += 1
    # unique open members per category requires sets
    oc = {'mixed': set(), 'open_only': set()}
    for g in groups:
        if g['category'] in oc:
            for m in g['members']:
                if m['status'] == 'open':
                    oc[g['category']].add(m['key'])
    total_open = sum(1 for r in rows if r['status'] == 'open')
    total_matched = sum(1 for r in rows if r['status'] == 'matched')
    total_other = sum(1 for r in rows if r['status'] == 'other')

    doc = {
        'chat': '2r-dup',
        'generated': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'origin_main': origin_sha,
        'functions_source': 'origin/main:build/functions.json' if from_git else 'build/functions.json',
        'functions_total': len(rows),
        'decoded_total': len(info),
        'skipped': skipped,
        'rule': rule_used,
        'normalise_rule': 'blank 4-byte direct call/jump targets, 4-byte RIP-relative displacements, 8-byte/4-byte absolute image addresses (image range 0x140000000..0x140000000+0x2000000), and ignore leading nop/int3/zero padding and the epilogue (trailing padding and final ret)',
        'relax_order': ['normalised_bytes_exact', 'same_size_and_instruction_count', 'same_size_only'],
        'class_counts': {
            'mixed': counts.get('mixed', 0),
            'open_only': counts.get('open_only', 0),
            'matched_only': counts.get('matched_only', 0),
            'other_only': counts.get('other_only', 0),
        },
        'group_count': len(groups),
        'open_functions_total': total_open,
        'matched_functions_total': total_matched,
        'other_functions_total': total_other,
        'open_functions_covered': len(open_covered),
        'open_functions_covered_mixed': len(oc['mixed']),
        'open_functions_covered_open_only': len(oc['open_only']),
        'matched_functions_covered': len(matched_covered),
        'groups': groups,
    }
    json.dump(doc, open(OUT_JSON, 'w', encoding='utf-8'), indent=1, ensure_ascii=False)

    lines = ['# Duplicate function bodies', '',
             'Generated: %s  ' % doc['generated'],
             'Origin/main: `%s`  ' % origin_sha,
             'Functions source: `%s` (%d functions, %d decoded, %d skipped)  ' % (
                 doc['functions_source'], len(rows), len(info), len(skipped)),
             'Rule that gave the groups: **%s**  ' % rule_used,
             'Normalise rule: %s  ' % doc['normalise_rule'], '',
             '- mixed open+matched groups: **%d**' % doc['class_counts']['mixed'],
             '- open-only groups: **%d**' % doc['class_counts']['open_only'],
             '- matched-only groups: **%d**' % doc['class_counts']['matched_only'],
             '- other-only groups (not in the three classes): %d' % doc['class_counts']['other_only'],
             '- open functions covered by mixed + open-only groups: **%d** (mixed %d, open-only %d)' % (
                 len(open_covered), len(oc['mixed']), len(oc['open_only'])),
             '- open functions total: %d; matched functions total: %d; other: %d' % (
                 total_open, total_matched, total_other), '']
    for cat, title in [('mixed', 'Mixed open + matched groups'),
                       ('open_only', 'Open-only groups'),
                       ('matched_only', 'Matched-only groups')]:
        lines.append('## %s' % title)
        lines.append('')
        gs = [g for g in groups if g['category'] == cat]
        if not gs:
            lines.append('None.')
            lines.append('')
            continue
        for g in gs:
            lines.append('- **%s** — size %s B; family `%s`; members %d (open %d, matched %d%s): %s' % (
                g['id'], g['size'], g['family_tag'], g['member_count'], g['open_count'], g['matched_count'],
                (', other %d' % g['other_count']) if g['other_count'] else '',
                ', '.join('%s [%s%s, %dB%s]' % (
                    m['key'], m['status'],
                    ('/' + '/'.join(m['queue'])) if m['queue'] else '',
                    m['size'],
                    (', ' + m['module']) if m['module'] else '') for m in g['members'])))
        lines.append('')
    open(OUT_MD, 'w', encoding='utf-8').write('\n'.join(lines))
    print('rule', rule_used, 'groups', len(groups), 'classes', doc['class_counts'],
          'open_covered', len(open_covered), 'skipped', len(skipped), 'in %.1fs' % (time.time() - t0), flush=True)
    for g in groups[:20]:
        print(g['id'], g['category'], g['size'], g['family_tag'], g['member_count'],
              [m['key'] + ':' + m['status'] for m in g['members'][:8]], flush=True)


if __name__ == '__main__':
    main()
