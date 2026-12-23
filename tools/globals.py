#!/usr/bin/env python3
"""Declare each global as the object it is.

  globals.py [--jobs N] [--limit N] [--commit]

Many verified sources name a variable `extern char g_X[];` and convert it where it is used: `(String_140035890*)g_X`. Where
every conversion of a variable, in all units, is to one struct, the variable is that struct: its declaration becomes
`extern String_140035890 g_X;` and its uses `&g_X`, in every unit that declares it. match.py judges each unit; a variable
that any of its units can't take stays as it was everywhere, so one variable never gets two types."""
import argparse, collections, json, os, re, shutil, sys, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import consistency
from signatures import NOT_TYPES, declared_types

DECL = re.compile(r'^([ \t]*)extern\s+((?:"C"\s+)?)([^;=()\n]*?)\b(\w+)\s*(\[[^;\n]*\])?\s*;[ \t]*//\s*(0x[0-9A-Fa-f]{9,16})([^\n]*)', re.M)
STAND_IN = re.compile(r'^(?:const\s+)?(?:unsigned\s+)?(?:char|void\s*\*|int|uint8_t|long long|unsigned long long)\s*(?:const)?$')
CAST = r'(?:reinterpret_cast<\s*(?:const\s+)?([\w:]+)\s*\*\s*>\s*\(\s*&?\s*%s\s*\)|\(\s*(?:const\s+)?([\w:]+)\s*(?:const\s*)?\*\s*\)\s*(?:\(\s*&?\s*%s\s*\)|&?\s*%s\b(?!\s*[\[+\-])))'


def strip(text):
    return re.sub(r'//[^\n]*', '', text)


def survey():
    """(variable -> the one struct it is converted to, variable -> its units, unit -> variables)"""
    types, stand_in, units = collections.defaultdict(collections.Counter), collections.defaultdict(lambda: True), collections.defaultdict(set)
    typed = collections.defaultdict(set)         # units that declare it as the struct already
    for v in sorted(os.listdir(os.path.join(Q, 'matched'))):
        p = os.path.join(Q, 'matched', v, 'candidate.cpp')
        if not os.path.exists(p):
            continue
        t = open(p, encoding='utf-8', errors='replace').read()
        code = None
        for m in DECL.finditer(t):
            va, n = va_key(m.group(6)), m.group(4)
            units[va].add(v)
            if not (m.group(5) and STAND_IN.match(m.group(3).strip())):
                # declared as a struct already: that is a vote for it; a pointer, a number or an array of structs settles it
                x = re.fullmatch(r'(?:const\s+)?(?:struct\s+)?([A-Za-z_]\w*)', m.group(3).strip())
                if x and not m.group(5) and x.group(1) not in NOT_TYPES and not re.fullmatch(r'u?int\d+_t', x.group(1)):
                    types[va][x.group(1)] += 1
                    typed[va].add(v)
                else:
                    stand_in[va] = False
                continue
            code = code if code is not None else strip(t)
            for c in re.finditer(CAST % (n, n, n), code):
                x = c.group(1) or c.group(2)
                if x not in NOT_TYPES and x not in ('uint8_t', 'int64_t', 'uint64_t', 'uint32_t', 'int32_t'):
                    types[va][x] += 1
    pick = {va: next(iter(c)) for va, c in types.items() if len(c) == 1 and stand_in[va]}
    by = collections.defaultdict(set)
    for va in pick:
        for v in units[va] - typed[va]:
            by[v].add(va)
    pick = {va: t for va, t in pick.items() if units[va] - typed[va]}
    return pick, {va: units[va] - typed[va] for va in pick}, by


def retype(text, want):
    """The unit with the variables in want ({address: struct}) declared as what they are."""
    for m in list(DECL.finditer(text)):
        va = va_key(m.group(6))
        if va not in want or not m.group(5):
            continue
        t, n = want[va], m.group(4)
        const = 'const ' if re.match(r'const\b', m.group(3).strip()) else ''
        head = '' if t.split('::')[-1] in declared_types(text[:m.start()]) else '%sstruct %s;\n' % (m.group(1), t)
        if head and re.search(r'\b(?:class|union|enum|typedef)\b[^;{]*\b%s\b' % re.escape(t), text) or '::' in t:
            raise ValueError('its type is declared later')
        mark = '\0DECL\0'
        text = text.replace(m.group(0), mark, 1)
        out = []
        for l in text.split('\n'):
            c, sep, note = l.partition('//') if '"' not in l.split('//')[0] else (l, '', '')
            if re.search(r'\b%s\b' % n, c):
                c = re.sub(CAST % (n, n, n), lambda x: '&' + n if (x.group(1) or x.group(2)) == t else x.group(0), c)
                # another conversion, or an address used as it stands
                c = re.sub(r'(?<![&\w.>])%s\b(?=\s*[\[+])' % n, '((char*)&%s)' % n, c)
                c = re.sub(r'(?<![&\w.>])%s\b' % n, '&' + n, c)
                c = re.sub(r'&&%s\b' % n, '&' + n, c) if not re.search(r'\w\s*&&%s' % n, c) else c
                c = re.sub(r'\(&%s\)\s*->\s*' % n, n + '.', c)
            out.append(c + sep + note)
        text = '\n'.join(out)
        text = text.replace(mark, '%s%sextern %s%s%s %s;   // %s%s' % (head, m.group(1), m.group(2), const, t, n, va, m.group(7)), 1)
    return text


IMG = None


def work(job):
    global IMG
    import match
    v, want = job
    if IMG is None:
        IMG = Image(settings()['image'])
    src = os.path.join(Q, 'matched', v, 'candidate.cpp')
    d = os.path.join(WORK, '_globals', v)
    os.makedirs(d, exist_ok=True)
    path, old = os.path.join(d, 'candidate.cpp'), os.path.join(d, 'before.cpp')
    text0 = open(src, encoding='utf-8', errors='replace').read()
    shutil.copy(src, old)

    def good(w):
        try:
            text = retype(text0, w)
        except ValueError as e:
            return False, str(e)
        open(path, 'w', encoding='utf-8').write(text)
        try:
            r = match.run(va_key(v), path, IMG, log=False)
        except Exception as e:
            return False, str(e)[:200]
        if r['status'] == 'EQUAL':
            return True, ''
        if r['status'] == 'INCONSISTENT':
            # the tree still has the old type for these variables until the whole change is in
            mine = lambda p: any(k in p.upper() for k in (short(x) for x in w))
            left = [p for p in consistency.check(path, va_key(v)) if not mine(p)]
            if len(left) <= len(consistency.check(old, va_key(v))):
                return True, ''
        return False, r['status'] + ' ' + (r.get('problems') or [''])[0][:200]
    ok, why = good(want)
    if ok:
        return v, [], ''
    bad = []
    if len(want) > 1:
        bad = [k for k in want if not good({k: want[k]})[0]]
        rest = {k: t for k, t in want.items() if k not in bad}
        if rest and not good(rest)[0]:
            bad = list(want)
    else:
        bad = list(want)
    return v, bad, why


def apply(vs):
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    for v in vs:
        dst = os.path.join(Q, 'matched', v)
        cand = os.path.join(dst, 'candidate.cpp')
        new = open(os.path.join(WORK, '_globals', v, 'candidate.cpp'), encoding='utf-8').read()
        if not os.path.exists(cand) or open(cand, encoding='utf-8', errors='replace').read() == new:
            continue
        res = json.load(open(os.path.join(dst, 'result.json')))
        old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
        shutil.copy(cand, os.path.join(dst, old))
        open(cand, 'w', encoding='utf-8').write(new)
        res.setdefault('reworks', []).append(dict(contributor='globals', chat=None, verified=now, verifier=settings().get('name'),
                                                  what=['variables declared as the objects they are'], replaced=old))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    pick, units, by = survey()
    print('%d variables have one type, in %d units' % (len(pick), len(by)), flush=True)
    if a.limit:
        keep = sorted(pick)[::max(1, len(pick) // a.limit)][:a.limit]
        pick = {k: pick[k] for k in keep}
        by = {v: s & set(keep) for v, s in by.items() if s & set(keep)}
    dropped, done, t0 = set(), set(), time.time()
    todo = set(by)
    while todo:                         # a unit is judged again when one of its variables is dropped elsewhere
        jobs = [(v, {k: pick[k] for k in by[v] if k not in dropped}) for v in sorted(todo)]
        done -= todo
        todo = set()
        jobs = [j for j in jobs if j[1]]
        with Pool(a.jobs) as pool:
            for i, (v, bad, why) in enumerate(pool.imap_unordered(work, jobs, chunksize=4)):
                done.add(v)
                if bad:
                    print('  %s: %s stay(s): %s' % (v, ' '.join(sorted(bad)), why), flush=True)
                for k in bad:
                    if k not in dropped:
                        dropped.add(k)
                        todo |= units[k] & set(by)
                if i % 200 == 199:
                    print('%d/%d %.0fs, %d dropped' % (i + 1, len(jobs), time.time() - t0, len(dropped)), flush=True)
    done = sorted(v for v in done if any(k not in dropped for k in by[v]))
    print('done: %d variables in %d units; %d kept as they were' % (len(pick) - len(dropped), len(done), len(dropped)))
    if a.commit and done:
        commit_and_push(['queue/matched'], 'globals: %d variables declared as the objects they are, in %d sources'
                        % (len(pick) - len(dropped), len(done)), lambda: apply(done), tries=40)


if __name__ == '__main__':
    main()
