"""Which struct names in the verified tree are the same type (owner side).

Verified units each declare their own structs, so one game type appears under many names (D2UnitStrc, Object_1401B5340,
Game_14024AAB0...). Two names are the same type when a function's verified definition types a parameter (or its
return) as one and a verified caller types the same slot as the other. A link is kept only when:

  - the proven members of the two sides (build/members.json) agree: no offset where they have members of different
    sizes, no member of one that straddles a member of the other;
  - and it is backed by two witnesses (two functions or two callers), or by two members both sides prove at
    the same offset;
  - and it does not join two established names (D2...Strc with no address in it, or a name used by 25+ units):
    those are distinct types until a person says otherwise.

Writes build/type_unify.json: one entry per cluster of two or more names, with the name it should take, its
members merged from every name, the witnesses, and the links refused and why.

    python tools/typeunify.py            # build and summarise
    python tools/typeunify.py --show D2UnitStrc
"""
import argparse
import collections
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import consistency  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MATCHED = os.path.join(ROOT, 'queue', 'matched')
OUT = os.path.join(ROOT, 'build', 'type_unify.json')
SCALAR = {'void', 'char', 'unsigned', 'int', 'short', 'long', 'float', 'double', 'bool', 'wchar_t', 'BYTE', 'WORD',
          'DWORD', 'uint8_t', 'uint16_t', 'uint32_t', 'uint64_t', 'int8_t', 'int16_t', 'int32_t', 'int64_t', 'size_t',
          'BOOL', 'HANDLE', 'LPVOID', 'QWORD'}
ADDR = re.compile(r'[0-9A-Fa-f]{8,}')
NOUNS = {'unit', 'room', 'game', 'client', 'item', 'monster', 'player', 'level', 'act', 'drlg', 'path', 'skill',
         'stats', 'statlist', 'inventory', 'quest', 'missile', 'tile', 'party', 'packet', 'event', 'string', 'file',
         'archive', 'texture', 'sound', 'widget', 'panel', 'font', 'map', 'waypoint', 'pet', 'merc', 'automap'}


def noun(n):
    """The game noun a struct name is about (Room_14006C8A0 -> room, D2ActiveRoomStrc -> room), or None."""
    s = ADDR.sub('', n).lower().replace('strc', '').strip('_')
    s = s[2:] if s.startswith('d2') else s
    hits = [w for w in NOUNS if s == w or s.endswith(w) or s.startswith(w + '_')]
    return max(hits, key=len) if hits else None


def split_proto(proto):
    m = re.match(r'(.*?)\((.*)\)\s*(const)?$', proto.strip())
    if not m:
        return None, []
    args, depth, cur = [], 0, ''
    for ch in m.group(2):
        if ch == ',' and depth == 0:
            args.append(cur.strip())
            cur = ''
            continue
        depth += ch in '<(['
        depth -= ch in '>)]'
        cur += ch
    if cur.strip():
        args.append(cur.strip())
    return m.group(1).strip(), args


def pointee(t):
    """The struct name a pointer or reference type points at, or None."""
    t = re.sub(r'\b(const|volatile|struct|class|union)\b', ' ', t or '')
    m = re.match(r'^\s*([A-Za-z_]\w*)\s*[*&]+\s*$', t)
    if not m or m.group(1) in SCALAR:
        return None
    return m.group(1)


def layout_conflict(a, b):
    """First disagreement between two member maps {name: [offset, size, decl, va]}, or None."""
    sa = sorted({(v[0], v[1]) for v in a.values()})
    sb = sorted({(v[0], v[1]) for v in b.values()})
    for oa, za in sa:
        for ob, zb in sb:
            if oa == ob and za != zb:
                return f'+0x{oa:X}: {za} bytes vs {zb}'
            if oa < ob < oa + za and ob + zb > oa + za:
                return f'+0x{ob:X} straddles +0x{oa:X}'
    return None


def shared_members(a, b):
    return len({(v[0], v[1]) for v in a.values()} & {(v[0], v[1]) for v in b.values()})


def collect():
    defs, uses, users = {}, collections.defaultdict(list), collections.defaultdict(set)
    for v in sorted(os.listdir(MATCHED)):
        path = os.path.join(MATCHED, v, 'candidate.cpp')
        if not os.path.exists(path):
            continue
        try:
            text = open(path, errors='replace').read()
            ds = consistency.declarations(path)
        except Exception:
            continue
        for name in set(re.findall(r'\b(?:struct|class)\s+([A-Za-z_]\w*)', text)):
            users[name].add(v)
        for d in ds:
            if d['kind'] == 'def':
                defs[d['va']] = (v, d['proto'])
            elif d['kind'] == 'func':
                uses[d['va']].append((v, d['proto']))
    return defs, uses, users


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--show')
    args = ap.parse_args()
    if args.show:
        data = json.load(open(OUT))
        for c in data['clusters']:
            if args.show in c['names']:
                print(json.dumps(c, indent=1))
        return
    members = json.load(open(os.path.join(ROOT, 'build', 'members.json')))
    defs, uses, users = collect()
    witnesses = collections.defaultdict(set)
    for va, (unit, dproto) in defs.items():
        r0, p0 = split_proto(dproto)
        for caller, uproto in uses.get(va, []):
            r1, p1 = split_proto(uproto)
            if len(p0) != len(p1):
                continue
            for i, (a, b) in enumerate([(r0, r1)] + list(zip(p0, p1))):
                na, nb = pointee(a), pointee(b)
                if na and nb and na != nb:
                    witnesses[tuple(sorted((na, nb)))].add(f'{va}#{i}<-{caller}')

    def established(n):
        return n.startswith('D2') and n.endswith('Strc') and not ADDR.search(n)

    parent, layout = {}, {}

    def find(x):
        parent.setdefault(x, x)
        layout.setdefault(x, dict(members.get(x, {})))
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    kept, refused = [], []
    # strongest evidence first, so a weak link cannot pull a cluster the wrong way
    order = sorted(witnesses.items(), key=lambda kv: -(len(kv[1]) + 10 * shared_members(
        members.get(kv[0][0], {}), members.get(kv[0][1], {}))))
    for (a, b), wit in order:
        ra, rb = find(a), find(b)
        if ra == rb:
            continue
        la, lb = layout[ra], layout[rb]
        bad = layout_conflict(la, lb)
        est = [n for n in {ra, rb} | {x for x in parent if find(x) in (ra, rb)} if established(n)]
        if bad:
            refused.append(dict(a=a, b=b, why='layout ' + bad, witnesses=sorted(wit)[:5]))
            continue
        if len(set(est)) > 1:
            refused.append(dict(a=a, b=b, why='joins established ' + ', '.join(sorted(set(est))[:3]),
                                witnesses=sorted(wit)[:5]))
            continue
        na = {noun(x) for x in parent if find(x) == ra} - {None}
        nb = {noun(x) for x in parent if find(x) == rb} - {None}
        if na and nb and not na & nb and shared_members(la, lb) < 2:
            refused.append(dict(a=a, b=b, why=f'nouns differ {"/".join(sorted(na))} vs {"/".join(sorted(nb))}',
                                witnesses=sorted(wit)[:5]))
            continue
        if len(wit) < 2 and shared_members(la, lb) < 2:
            refused.append(dict(a=a, b=b, why='one witness, under two shared members', witnesses=sorted(wit)))
            continue
        merged = dict(la)
        for k, v in lb.items():
            merged.setdefault(k, v)
        parent[ra] = rb
        layout[rb] = merged
        kept.append((a, b, sorted(wit)))

    groups = collections.defaultdict(list)
    for x in list(parent):
        groups[find(x)].append(x)
    links = collections.defaultdict(list)
    for a, b, wit in kept:
        links[find(a)].append(dict(a=a, b=b, witnesses=wit[:5]))
    clusters = []
    for root, names in groups.items():
        if len(names) < 2:
            continue
        est = [n for n in names if established(n)]
        best = max(names, key=lambda n: (not ADDR.search(n), len(users[n]), -len(n)))
        canon = est[0] if est and 3 * len(users[est[0]]) >= len(users[best]) else best
        clusters.append(dict(name=canon, names=sorted(names, key=lambda n: (n != canon, n)),
                             units=sum(len(users[n]) for n in names),
                             members={k: v for k, v in sorted(layout[root].items(), key=lambda kv: kv[1][0])},
                             links=links[root]))
    clusters.sort(key=lambda c: -c['units'])
    json.dump(dict(clusters=clusters, refused=refused), open(OUT, 'w'), indent=1)
    n_names = sum(len(c['names']) for c in clusters)
    print(f'{len(witnesses)} candidate links, {len(kept)} kept, {len(refused)} refused')
    print(f'{len(clusters)} clusters cover {n_names} names (would become {len(clusters)})')
    why = collections.Counter(r['why'].split(' ')[0] + ' ' + r['why'].split(' ')[1] for r in refused)
    print('refused:', dict(why))
    for c in clusters[:15]:
        print(f"  {c['name']:40} {len(c['names']):3} names {c['units']:5} units {len(c['members']):3} members  "
              + ', '.join(c['names'][1:5]))


if __name__ == '__main__':
    main()
