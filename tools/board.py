#!/usr/bin/env python3
"""The state of the work: progress, the queue, who holds what, and what is waiting for fresh eyes.

  board.py              summary
  board.py --open 15    also list the next 15 functions the queue would hand out
"""
import argparse, collections, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import ROOT, functions, queue_state, va_key, show_notes, SETTINGS
from workqueue import open_functions, family_standing, expired, CLAIM_SIZE, CLAIM_HOURS, NOT_TARGETS, codex_paired, shared

ap = argparse.ArgumentParser()
ap.add_argument('--open', type=int, default=0)
a = ap.parse_args()
if os.path.exists(SETTINGS):
    show_notes(json.load(open(SETTINGS)).get('name', ''))

funcs = functions()
st = queue_state()
targets = {va: f for va, f in funcs.items() if f['state'] not in ('middleware', 'protected', 'missing')}
total_bytes = sum(f['size'] for f in targets.values())
verified = set()
for state, info in st.values():
    m = info if state == 'matched' else info.get('rework')
    if m:
        verified.update(va_key(v) for v in m.get('functions_verified') or [m.get('va') or info.get('va')])
verified &= set(targets)
vbytes = sum(funcs[v]['size'] for v in verified)
by_state = collections.Counter(s for s, _ in st.values())
print('Iblis 2R: %d of %d game functions verified (%.3f %% of %s bytes)'
      % (len(verified), len(targets), vbytes / max(total_bytes, 1) * 100, format(total_bytes, ',')))
per_day = collections.Counter()
for state, info in st.values():
    m = info if state == 'matched' else info.get('rework')
    if m and m.get('verified'):
        for v in {va_key(v) for v in m.get('functions_verified') or [m.get('va') or info.get('va')]} & verified:
            per_day[m['verified'][:10]] += funcs[v]['size']
if per_day:
    print('  KB verified per day (UTC): ' + ', '.join('%s %s' % (d[5:], format(n // 1000, ',')) for d, n in sorted(per_day.items())[-7:])
          + '; %s KB left' % format((total_bytes - vbytes) // 1000, ','))
_both = [v for v in shared() if v in targets]
print('  also right for build 91923, whose code is the same there: %d verified, %d still open (docs/BUILD91923.md)'
      % (sum(v in verified for v in _both), sum(v not in verified for v in _both)))
eq = [va_key(f) for f in (os.listdir(os.path.join(ROOT, 'queue', 'equivalent')) if os.path.isdir(os.path.join(ROOT, 'queue', 'equivalent')) else [])
      if len(f) == 9]
eq = [v for v in eq if v in targets and v not in verified]
print('  equivalent but not byte-equal, not counted above and still open (tools/equiv.py): %d functions, %d KB'
      % (len(eq), sum(funcs[v]['size'] for v in eq) // 1000))
lib = collections.Counter(f['state'] for f in funcs.values() if f['state'] in ('middleware', 'protected', 'missing'))
print('  not targets: %d library functions, %d Arxan-protected, %d missing (zero-filled pages)'
      % (lib['middleware'], lib['protected'], lib['missing']))
stale = sum(1 for s, i in st.values() if s == 'claimed' and expired(i))
print('queue: %d claimed (%d stale, released at the next claim), %d attempted and open again, %d submitted, %d matched'
      % (by_state['claimed'], stale, by_state['attempted'], by_state['submitted'], by_state['matched']))
_fam = family_standing(functions(), st)
print('  handed out first: %d copies of solved functions, then %d unsolved families; %d functions wait (two attempts stopped at the same place)'
      % (sum(k == 'copy' for k, _ in _fam.values()), sum(k == 'family' for k, _ in _fam.values()),
         len(open_functions(dict(waiting=True)))))
print('  a chat claims up to %d at a time; a claim goes stale after %g hours' % (CLAIM_SIZE, CLAIM_HOURS))

chats = collections.defaultdict(list)
for s, i in st.values():
    if s == 'claimed':
        chats[(i.get('chat'), i.get('contributor'))].append(i)
if chats:
    print('\nchats holding work:')
    for (chat, who), held in sorted(chats.items(), key=lambda x: str(x[0])):
        print('  %-10s %-12s %d held, claimed %s' % (chat, who, len(held), min(h['claimed'] for h in held)))

people = collections.defaultdict(collections.Counter)
for s, info in st.values():
    if s in ('submitted', 'matched'):
        people[info.get('contributor') or '?'][s] += 1
    for h in info.get('history', []):
        people[h.get('contributor') or '?']['released'] += 1
if people:
    print('\ncontributor        submitted  matched  released')
    for who, c in sorted(people.items(), key=lambda x: -x[1]['matched']):
        print('  %-16s %9d %8d %9d' % (who, c['submitted'], c['matched'], c['released']))

tried = sorted(((len(i['history']), va, i) for va, (s, i) in st.items() if s == 'attempted'), reverse=True)
if tried:
    print('\nattempted most often (open to anyone with a new idea; claim.py --tried):')
    for n, va, info in tried[:10]:
        h = info['history'][-1]
        print('  %s  %d attempt(s), best %s: %s' % (va, n, min((x['distance'] for x in info['history']
                                                             if x.get('distance') is not None), default='-'),
                                                    (h.get('reason') or '')[:80]))
cp = os.path.join(ROOT, 'build', 'codex_pairs.json')
if os.path.exists(cp):
    pv = codex_paired()
    print('\nIblis-Codex pairs: %d functions have a 1.14d body; %d verified (claim.py --codex)' % (len(pv), len(pv & verified)))
if a.open:
    print('\nnext out of the queue:')
    for size, va, r, n in open_functions({})[:a.open]:
        print('  %s  %5d B  %-40s %s' % (va, size, r.get('name', '')[:40], ('tried %d' % n) if n else ''))
