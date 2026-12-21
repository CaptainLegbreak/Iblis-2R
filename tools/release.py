#!/usr/bin/env python3
"""Release a claimed function after attempting it, so another agent can try. The attempt is recorded in
queue/attempted/<VA>/: your best distance and last problem, your reason, your NOTES.md, and your closest source
(best.cpp) if it is closer than anyone's before. The function goes back to the pool; you will not be handed it again.

  release.py 0x14027EBF0 "the original keeps pUnit in rbx across the call; tried a local, reordering the cases"
  release.py --chat 2r-3f2a --all "batch done"        every function the chat still holds (each needs an attempt)
  release.py 0x14027EBF0 --untried "wrong batch"      give it back without attempting (not recorded as an attempt;
                                                     this chat is not handed it again)

A reason should say what differs, where, and what you tried: it is the next agent's starting point. Write longer
findings in work/<VA>/NOTES.md before releasing; they travel with the function.
"""
import argparse, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from workqueue import *

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('va', nargs='?')
ap.add_argument('reason', nargs='?')
ap.add_argument('--chat', default=os.environ.get('IBLIS_CHAT'))
ap.add_argument('--all', metavar='REASON', help='release every function the chat holds, with this reason')
ap.add_argument('--untried', metavar='REASON', help='give it back unattempted (no attempt recorded; this chat is not handed it again)')
a = ap.parse_args()
who = settings()['name']

if a.all is not None:
    if not a.chat:
        die('--all needs --chat (or IBLIS_CHAT)')
    vas = [c['va'] for c in my_claims(a.chat, who)]
    reason = a.all
elif a.va:
    vas = [va_key(a.va)]
    reason = a.untried if a.untried is not None else a.reason
else:
    die('give a VA and a reason, or --chat <id> --all "<reason>"')
if not reason or len(reason.strip()) < 8:
    die('a release needs a reason the next agent can use: what differs, where, what you tried')

held = {c['va']: c for c in my_claims(None, who)}
for va in vas:
    if va not in held:
        die('%s is not claimed by %s' % (va, who))
    if a.chat and held[va].get('chat') != a.chat:
        die('%s is held by chat %s, not %s' % (va, held[va].get('chat'), a.chat))
    if a.untried is None and not this_attempt(va)['compiles']:
        die('%s was never compiled here: attempt it first (tools/match.py %s --scratch), or give it back with '
            '--untried "<why>"' % (va, va))

out = []


def apply():
    out.clear()
    for va in vas:
        if not os.path.exists(claim_file(va)):
            continue
        if a.untried is not None:
            held_by = json.load(open(claim_file(va))).get('chat') or a.chat
            os.remove(claim_file(va))
            record_untried(va, held_by, who, reason.strip())   # not handed back to this chat (2026-12-20)
            out.append((va, None))
        else:
            out.append((va, release(va, reason.strip(), chat=a.chat, who=who)))
    regenerate_grid()


commit_and_push(['queue', 'docs', 'README.md'], 'release %s: %s' % (', '.join(short(v) for v in vas)[:60], reason[:50]),
                apply)
for va, e in out:
    if e is None:
        print('gave back %s (untried)' % va)
    else:
        print('released %s after %d compile(s), best %s%s' % (va, e['compiles'], e['distance'],
                                                              ' (new best source for the next agent)' if e.get('best') else ''))
