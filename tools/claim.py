#!/usr/bin/env python3
"""Claim a batch of functions to attempt. Each claim is a commit under queue/claimed/; the push is the lock.

  claim.py                              start a chat: prints its id and claims a batch (at most claim_size in build/config.json, now 25)
  claim.py --chat 2r-3f2a               the next batch for that chat, or as many as fit under the limit when it still holds some
  claim.py --chat 2r-3f2a --count 3     a smaller batch
  claim.py --chat 2r-3f2a --codex       only functions Iblis-Codex has a 1.14d body for (fastest to match)
  claim.py --chat 2r-3f2a --fresh       only functions nobody has attempted or given back untried yet
  claim.py --chat 2r-3f2a --tried       only functions other agents attempted and released (start from their best)
  claim.py --chat 2r-3f2a --waiting     only functions held back because two attempts stopped at the same place: for a
                                        new idea or a tool change, not for another try of the same kind
  claim.py --chat 2r-3f2a --file Units.cpp / --module D2Client / --named / --max-size 200 / --min-size 64
  claim.py --chat 2r-3f2a --area skills only one part of the game (its Iblis-Codex folder, D2Game/SKILLS and the like):
                                        functions of one area share helpers, so one chat stays in one; --areas lists them
  claim.py --chat 2r-3f2a --order size  the old order (smallest first), for this claim only
  claim.py --chat 2r-3f2a --va 0x140237CA0         one specific function; several (up to the limit) go in one commit and one push,
                                                   and one that isn't open is named and left out
  claim.py --chat 2r-3f2a --rework 0x140237CA0     a verified function, to rewrite its source closer to the original
  claim.py --mine [--chat 2r-3f2a]      what you hold

Hand-out order: copies of an already solved function first, then unsolved families (functions with the same code,
build/families.json), the largest first and one member of each, then single functions. A function whose latest attempt
got no closer than an earlier one is not handed out (see --waiting). --va and --list take anything open.

Order of the single functions (bottom-up, build/config.json "claim_order"): fewest attempts first, then functions whose direct
callees are all resolved (submitted, verified, or not targets), the most-called first, then the smallest; Iblis-Codex
pairs come before all of these (owner, 2026-12-22). So a function's callees come before it, and the small functions LTCG inlined into big ones come first of all
(tools/callgraph.py). --order size restores the old order: attempts, Codex pairs, smallest. A chat never gets back a
function it already attempted, and holds at most claim_size functions at a time: finish some (tools/submit.py, or tools/release.py
after attempting it) to claim more. A claim older than claim_hours (build/config.json) is released for its
chat automatically and the function is open again.

The chat id can also come from the environment: IBLIS_CHAT=2r-3f2a.
"""
import argparse, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from workqueue import *

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--chat', default=os.environ.get('IBLIS_CHAT'))
ap.add_argument('--count', type=int, default=CLAIM_SIZE)
ap.add_argument('--va', nargs='+')
ap.add_argument('--file')
ap.add_argument('--module')
ap.add_argument('--area', help='only this part of the game, by its Iblis-Codex folder (skills, quests, d2common/items; --areas)')
ap.add_argument('--areas', action='store_true', help='list the areas: open functions, never tried, KB open')
ap.add_argument('--name')
ap.add_argument('--named', action='store_true', help='only functions that already have a name')
ap.add_argument('--max-size', type=int)
ap.add_argument('--min-size', type=int)
ap.add_argument('--codex', action='store_true', help='only functions with an Iblis-Codex counterpart (fastest to match)')
ap.add_argument('--fresh', action='store_true', help='only functions nobody has attempted or given back untried')
ap.add_argument('--tried', action='store_true', help='only functions other agents attempted and released')
ap.add_argument('--waiting', action='store_true', help='only functions whose last two attempts stopped at the same place '
                '(for a new idea or a tool change)')
ap.add_argument('--rework', metavar='VA', nargs='+', help='claim verified functions to rewrite their sources closer to the original '
                'form; the verified source stays until the new one verifies')
ap.add_argument('--order', choices=('bottom-up', 'size'), help='hand-out order for this claim (default: claim_order '
                'in build/config.json, bottom-up)')
ap.add_argument('--list', metavar='FILE', help='only VAs listed in FILE, one per line (a fixed work list)')
ap.add_argument('--no-skip', action='store_true', help='also hand out functions listed in tools/skip_list.txt')
ap.add_argument('--mine', action='store_true')
a = ap.parse_args()
who = settings()['name']
show_notes(who)

if a.areas:
    funcs, st, rows = functions(), queue_state(), {}
    for va, area in areas().items():
        if funcs[va]['state'] in NOT_TARGETS:
            continue
        s, info = st.get(va, (None, {}))
        r = rows.setdefault(area, [0, 0, 0, 0])
        r[0] += 1
        if s not in ('submitted', 'matched'):
            r[1] += 1
            r[2] += not info.get('history')
            r[3] += funcs[va]['size']
    print('%-24s %9s %6s %11s %8s' % ('area', 'functions', 'open', 'never tried', 'KB open'))
    for area, r in sorted(rows.items(), key=lambda x: -x[1][3]):
        print('%-24s %9d %6d %11d %8d' % (area, r[0], r[1], r[2], r[3] / 1000))
    sys.exit(0)

if a.mine:
    held = my_claims(a.chat, who)
    for c in held:
        t = this_attempt(c['va'])
        st = 'not started' if not t['compiles'] else '%d compiles, best %s' % (t['compiles'], t['distance'])
        print('  %s  %5d B  %-8s %-40s %s' % (c['va'], c['size'], c['chat'], c['name'][:40], st))
    print('%d claim(s)' % len(held))
    sys.exit(0)

count = max(1, min(a.count, CLAIM_SIZE))
chat = a.chat or new_chat_id()
if not a.chat:
    print('new chat id: %s  (pass --chat %s to every later tool in this chat, or set IBLIS_CHAT)' % (chat, chat))
held = my_claims(chat, who)
room = CLAIM_SIZE - len(held)
count = min(count, room)
if room <= 0:
    print('%s holds %d function(s), the most a chat may: submit or release some first (claim.py --chat %s --mine).'
          % (chat, len(held), chat))
    for c in held:
        print('  %s  %5d B  %s' % (c['va'], c['size'], c['name']))
    sys.exit(1)


left_out = []       # why a function --va named could not be claimed


def apply():
    # stale claims of any chat go back to the pool first, with the expiry recorded
    for state, info in list(queue_state().values()):
        if state == 'claimed' and expired(info):
            release(info['va'], 'claim expired after %g hours' % CLAIM_HOURS, expired_claim=True)
    if a.rework:
        want, st = list(dict.fromkeys(va_key(v) for v in a.rework)), queue_state()
        if len(want) > room:
            die('at most %d functions at a time: %s holds %d, so it can take %d more' % (CLAIM_SIZE, chat, len(held), room))
        for va in want:
            if va not in st or st[va][0] != 'matched':
                die('%s is not verified: --rework is for improving a verified source (claim open functions with --va)' % va)
        cands = [(functions()[va]['size'], va, {}, 0) for va in want]
    elif a.va:
        want = list(dict.fromkeys(va_key(v) for v in a.va))
        if len(want) > room:
            die('at most %d functions at a time: %s holds %d, so it can take %d more' % (CLAIM_SIZE, chat, len(held), room))
        funcs, free, st, why = functions(), {c[1]: c for c in open_functions(dict(all=True))}, None, []
        for va in want:
            if va in free:
                continue
            st = st or queue_state()
            state = funcs[va]['state'] if va in funcs else None
            why.append('%s is not a function start in build/functions.json' % va if state is None else
                       '%s is %s: not a target' % (va, state) if state in NOT_TARGETS else
                       '%s is not open (%s)' % (va, st.get(va, ('?',))[0]))
        cands = [free[va] for va in want if va in free]
        if not cands:
            die('\n'.join(why))
        left_out[:] = why
    else:
        cands = open_functions(dict(module=a.module, file=a.file, area=a.area, name=a.name, named=a.named, max_size=a.max_size,
                                    min_size=a.min_size, codex=a.codex, fresh=a.fresh, tried=a.tried,
                                    waiting=a.waiting, all=bool(a.list)), chat,
                               order=a.order)
        if a.list:
            want = {va_key(l.split()[0]) for l in open(a.list) if l.strip() and not l.startswith('#')}
            cands = [c for c in cands if c[1] in want]
        skip_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'skip_list.txt')
        if not a.no_skip and os.path.exists(skip_path):
            skip = {va_key(l.split()[0]) for l in open(skip_path) if l.strip() and not l.startswith('#')}
            cands = [c for c in cands if c[1] not in skip]
        cands = cands[:count]
    batch = '%s-%s' % (chat, time.strftime('%Y%m%d%H%M%S'))
    via = 'rework' if a.rework else 'va' if a.va else 'filter'
    for size, va, row, n in cands:
        write_claim(va, chat, who, row, size, batch, via)
    return cands


got = commit_and_push(['queue'], 'claim (%s, %s)' % (chat, who), apply) or []
for why in left_out:
    print('  left out: ' + why)
for size, va, row, n in got:
    print('  %s  %5d B  %-40s %s%s' % (va, size, row.get('name', ''), row.get('file', ''),
                                      '  (attempted %d time(s) before: brief.py starts from the best)' % n if n else ''))
if got:
    st = queue_state()
    fam = family_standing(functions(), st)
    for size, va, row, n in got:
        kind, arg = fam.get(va, (None, None))
        if kind == 'copy':
            print('  %s is a copy of %s, already solved: python tools/family.py %s --twin %s --try' % (short(va), short(arg), va, arg))
        elif va in families() and not a.rework:
            left = sum(1 for v in families()[va] if st.get(v, ('',))[0] not in ('submitted', 'matched'))
            if left > 1:
                print('  %s stands for %d functions with the same code: solving it gives the queue the other %d as copies'
                      % (short(va), left, left - 1))
print('claimed %d; next: python tools/brief.py <VA> for each' % len(got))
if got:
    print('when every one is submitted or released: python tools/grind.py --chat %s  (it claims the next batch)' % chat)
