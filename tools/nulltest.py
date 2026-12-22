#!/usr/bin/env python3
"""Null tests the compiler folds and the original keeps: tries the forms it does not fold, on a near miss.

  nulltest.py <VA> [--src FILE]     FILE: default work/<VA>/best.cpp, else the closest released source

Link-time code generation inlined small functions (an iterator's operator++, a destructor's null check) after the pass that
drops a test another test already decides, so the original tests a pointer twice where a unit tests it once.
`(unsigned long long)p > 0` is the same instruction as `p != 0`, and the compiler does not connect it with the earlier
test (docs/MATCHING_LESSONS.md, "A null test the compiler drops"). This tries that form at each test of a plain pointer or
value, and as a guard before `p = p->pNext`, keeps what gets closer, and repeats.
"""
import argparse, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

EXPR = r'[A-Za-z_][\w]*(?:(?:->|\.)[A-Za-z_]\w*|\[\w+\])*'
WORDS = {'bool', 'true', 'false'}


def sites(text):
    """[(start, end, replacement, what)]: every single change this makes, as text edits."""
    out = []
    body = text.find('{')
    for m in re.finditer(r'\b(if|while)\s*\((!?)(%s)\)' % EXPR, text):
        neg, e = m.group(2), m.group(3)
        out.append((m.start(), m.end(), '%s ((unsigned long long)%s %s 0)' % (m.group(1), e, '<=' if neg else '>'), '%s %s%s' % (m.group(1), neg, e)))
    for m in re.finditer(r'\b(if|while)\s*\((%s) ([!=]=) (?:nullptr|NULL|0)\)' % EXPR, text):
        out.append((m.start(), m.end(), '%s ((unsigned long long)%s %s 0)' % (m.group(1), m.group(2), '<=' if m.group(3) == '==' else '>'), m.group(0)))
    for m in re.finditer(r'(\bfor\s*\([^;{}]*; )(!?)(%s)(;)' % EXPR, text):
        out.append((m.start(), m.end(), '%s(unsigned long long)%s %s 0;' % (m.group(1), m.group(3), '<=' if m.group(2) else '>'), 'for ' + m.group(3)))
    for m in re.finditer(r'(?<=[(&|] )(!?)(%s)(?= (?:&&|\|\|))|(?<=(?:&&|\|\|) )(!?)(%s)(?=\)| (?:&&|\|\|))' % (EXPR, EXPR), text):
        neg, e = (m.group(1), m.group(2)) if m.group(2) else (m.group(3), m.group(4))
        if e not in WORDS:
            out.append((m.start(), m.end(), '(unsigned long long)%s %s 0' % (e, '<=' if neg else '>'), '%s%s in a condition' % (neg, e)))
    for m in re.finditer(r'(?m)^([ \t]*)((%s) = \3->\w+;)' % EXPR, text):
        before = text[:m.start()].rstrip()
        if not re.search(r'if \([^\n]*%s[^\n]*\)$' % re.escape(m.group(3)), before):
            out.append((m.start(), m.end(), '%sif ((unsigned long long)%s > 0)\n%s    %s' % (m.group(1), m.group(3), m.group(1), m.group(2)), 'guard ' + m.group(3)))
    # and back again: a change that helped once can be one too many after another
    for m in re.finditer(r'\b(if|while) \(\(unsigned long long\)(%s) (<=|>) 0\)' % EXPR, text):
        out.append((m.start(), m.end(), '%s (%s%s)' % (m.group(1), '!' if m.group(3) == '<=' else '', m.group(2)), 'undo ' + m.group(0)))
    for m in re.finditer(r'(\bfor\s*\([^;{}]*; )\(unsigned long long\)(%s) (<=|>) 0;' % EXPR, text):
        out.append((m.start(), m.end(), '%s%s%s;' % (m.group(1), '!' if m.group(3) == '<=' else '', m.group(2)), 'undo for ' + m.group(2)))
    return [s for s in out if s[0] > body >= 0]


def search(va, text, img, budget=60, log=lambda *a: None):
    """(distance, text, status) of the closest source found. Greedy: the best single change, then again from there."""
    import match
    w = os.path.join(WORK, '_nulltest', short(va))
    os.makedirs(w, exist_ok=True)
    p = os.path.join(w, 'candidate.cpp')
    tried = {}

    def score(t):
        if t not in tried:
            open(p, 'w').write(t)
            try:
                r = match.run(va, p, img, log=False)
            except SystemExit:
                r = dict(status='REJECTED', problems=[''])
            d = match.distance(r)
            tried[t] = (0 if r['status'] in ('EQUAL', 'INCONSISTENT') else 10 ** 6 if d is None else d, r['status'], (r['problems'] or [''])[0][:200])
        return tried[t]
    import heapq
    best, cur = score(text), text
    log('start', best)
    # best first, sideways moves included: the closest sources so far are the ones changed again
    heap, n = [(best[0], 0, text)], 0
    while heap and best[0] and len(tried) < budget:
        d, _, t0 = heapq.heappop(heap)
        for a, b, new, what in sites(t0):
            if len(tried) >= budget:
                break
            t = t0[:a] + new + t0[b:]
            if t in tried:
                continue
            s = score(t)
            log(' ', what, s[:2])
            n += 1
            if s[0] <= d + 4:
                heapq.heappush(heap, (s[0], n, t))
            if s[0] < best[0]:
                best, cur = s, t
                log('kept', what, best)
                if not s[0]:
                    break
    return best[0], cur, best[1], best[2]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('va')
    ap.add_argument('--src')
    ap.add_argument('--budget', type=int, default=60)
    a = ap.parse_args()
    va = va_key(a.va)
    src = a.src or next((p for p in (os.path.join(WORK, short(va), 'best.cpp'), os.path.join(Q, 'attempted', short(va), 'best.cpp'))
                         if os.path.exists(p)), None)
    if not src:
        die('no source to start from: --src FILE')
    d, t, st, why = search(va, open(src).read(), Image(settings()['image']), a.budget, print)
    os.makedirs(os.path.join(WORK, short(va)), exist_ok=True)
    out = os.path.join(WORK, short(va), 'nulltest_draft.cpp')
    open(out, 'w').write(t)
    print(st, d, why, '\nwrote', os.path.relpath(out, ROOT))


if __name__ == '__main__':
    main()
