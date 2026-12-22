#!/usr/bin/env python3
"""Compare the best source of released functions again, with the tools as they are now.

  rejudge.py                     the functions that wait (two attempts stopped at the same place, workqueue.py waits)
  rejudge.py --all               every released function that has a best source
  rejudge.py --all --part 0/2    half of them, for two processes

A change to the judge (dropped arguments, guard layout, scheduling) often solves functions nobody has to touch again.
Run it after such a change. What compares EQUAL is written to work/<VA>/rejudged.cpp: claim it (claim.py --va <VA>),
copy it to candidate.cpp, match and submit it, and say in NOTES.md which chat wrote the source (it is printed). Then,
if the change could help the rest, set queue_reopen_after in build/config.json so the queue hands them out again.
"""
import argparse, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from workqueue import *
import family, match

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--all', action='store_true')
ap.add_argument('--part', default='0/1')
a = ap.parse_args()
k, n = (int(x) for x in a.part.split('/'))
img = Image(settings()['image'])


def compare(va, path):
    try:
        r = match.run(va, path, img, log=False)
    except SystemExit as e:
        return 'DIFF\n  %s' % e
    return '\n'.join([r['status']] + ['  ' + x for x in r['problems']])


vas = [va for _, va, _, _ in open_functions(dict(all=True) if a.all else dict(waiting=True))]
vas = sorted(va for va in vas if os.path.exists(os.path.join(attempted_dir(va), 'best.cpp')))[k::n]
print('%d released function(s) to compare' % len(vas), flush=True)
solved = 0
for va in vas:
    try:
        text = open(os.path.join(attempted_dir(va), 'best.cpp'), encoding='utf-8', errors='replace').read()
    except FileNotFoundError:
        continue            # solved by somebody meanwhile
    st, text, more = family.judge(va, text, compare=compare)
    if st in ('EQUAL', 'INCONSISTENT'):
        solved += st == 'EQUAL'
        by = [h for h in history(va) if h.get('best')] or history(va) or [{}]
        p = os.path.join(WORK, short(va), 'rejudged.cpp')
        open(p, 'w').write(text)
        print('%s %-12s source by %s  %s' % (va, st, by[-1].get('chat'), os.path.relpath(p, ROOT)), flush=True)
print('%d of %d are EQUAL now' % (solved, len(vas)))
