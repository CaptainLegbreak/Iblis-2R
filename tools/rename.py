#!/usr/bin/env python3
"""Give verified functions their names: the definition and every verified unit that declares them, judged again.

  rename.py NAMES.csv [--jobs N] [--commit]     NAMES.csv: address,name,source,evidence,module,file,note

Replaces the placeholder (sub_<VA>, or the address-made name its definition has) in every verified source that has it, keeps a source only if match.py still says EQUAL
(the replaced one stays beside it, recorded in result.json "reworks"), and adds the rows to build/curated_names.csv.
A name is taken back whole when its definition or any caller would stop matching."""
import argparse, collections, csv, json, os, re, shutil, sys, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

IMG = None
CURATED = os.path.join(ROOT, 'build', 'curated_names.csv')


def judge(job):
    global IMG
    import match
    v, text = job
    if IMG is None:
        IMG = Image(settings()['image'])
    d = os.path.join(WORK, '_rename', v)
    os.makedirs(d, exist_ok=True)
    p = os.path.join(d, 'candidate.cpp')
    res = []
    for t in (text, open(os.path.join(Q, 'matched', v, 'candidate.cpp'), encoding='utf-8', errors='replace').read()):
        open(p, 'w', encoding='utf-8').write(t)
        try:
            r = match.run(va_key(v), p, IMG, log=False)
            res.append((r['status'], r['problems']))
        except Exception as e:
            res.append(('ERROR', [str(e)]))
        if res[0][0] == 'EQUAL':
            break
    # a unit that was INCONSISTENT before for another reason may stay so, with no more to say than it had
    ok = res[0][0] == 'EQUAL' or (len(res) == 2 and res[0][0] == res[1][0] == 'INCONSISTENT' and len(res[0][1]) <= len(res[1][1]))
    return v, ok, res[0]


def apply(changed, rows):
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    for v, text in changed.items():
        dst = os.path.join(Q, 'matched', v)
        cand = os.path.join(dst, 'candidate.cpp')
        if not os.path.exists(cand) or open(cand, encoding='utf-8', errors='replace').read() == text:
            continue
        res = json.load(open(os.path.join(dst, 'result.json')))
        old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
        shutil.copy(cand, os.path.join(dst, old))
        open(cand, 'w', encoding='utf-8').write(text)
        res.setdefault('reworks', []).append(dict(contributor='rename', chat=None, verified=now, verifier=settings().get('name'),
                                                  what=['names'], replaced=old))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)
    have = {r['address'] for r in csv.DictReader(open(CURATED))}
    with open(CURATED, 'a', newline='') as f:
        w = csv.DictWriter(f, fieldnames=['address', 'name', 'source', 'evidence', 'module', 'file', 'note'], lineterminator='\n')
        w.writerows({k: r.get(k, '') for k in w.fieldnames} for r in rows if r['address'] not in have and r.get('source') != 'blizzard')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('names')
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    # what each function is called now: sub_<VA>, or a name made of its address that its definition uses
    reg = json.load(open(os.path.join(ROOT, 'build', 'registry.json')))['functions']
    rows = {}
    for r in csv.DictReader(open(a.names)):
        va = va_key(r['address'])
        row = dict(r, address=va)
        rows['sub_' + va[2:]] = row
        now = reg.get(va, {}).get('name', '').split('::')[-1]
        if now.upper().endswith(short(va).upper()):
            rows[now] = row
    pat = re.compile(r'\b(%s)\b' % '|'.join(sorted(rows, key=len, reverse=True)))
    units, uses = {}, collections.defaultdict(set)
    for v in sorted(os.listdir(os.path.join(Q, 'matched'))):
        p = os.path.join(Q, 'matched', v, 'candidate.cpp')
        if os.path.exists(p):
            t = open(p, encoding='utf-8', errors='replace').read()
            for n in set(pat.findall(t)):
                uses[v].add(n)
                units[v] = t
    bad = set()
    while units:
        new = {v: pat.sub(lambda m: m.group(1) if m.group(1) in bad else rows[m.group(1)]['name'], t) for v, t in units.items()}
        new = {v: t for v, t in new.items() if t != units[v]}
        with Pool(a.jobs) as pool:
            fails = [r for r in pool.imap_unordered(judge, new.items()) if not r[1]]
        for v, _, r in fails:
            print('would break %s: %s %s' % (v, r[0], r[1][:2]))
        more = {n for v, _, _ in fails for n in uses[v]} - bad
        more |= {n for n in rows if rows[n]['address'] in {rows[m]['address'] for m in more}}      # every form of a name
        if not more:
            break
        bad |= more
    gone = {rows[n]['address'] for n in bad}
    keep = list({r['address']: r for r in rows.values() if r['address'] not in gone}.values())
    print('%d name(s) in %d unit(s); taken back: %s' % (len(keep), len(new), ', '.join(rows[n]['name'] for n in bad) or 'none'))
    if a.commit and keep:
        commit_and_push(['queue/matched', 'build/curated_names.csv'], 'names: %s' % ', '.join(r['name'] for r in keep[:8]),
                        lambda: apply(new, keep), tries=40)


if __name__ == '__main__':
    main()
