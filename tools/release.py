#!/usr/bin/env python3
"""Release a claimed function after attempting it, so another agent can try. The attempt is recorded in
queue/attempted/<VA>/: your best distance and last problem, your reason, your NOTES.md, and your closest source
(best.cpp) if it is closer than anyone's before. The function goes back to the pool; you will not be handed it again.

  release.py 0x14027EBF0 "the original keeps pUnit in rbx across the call; tried a local, reordering the cases"
  release.py --batch work/releases.txt                several in one commit and one push: a line per function, its VA and
                                                     then its own reason; "0x14027EBF0 untried: wrong batch" gives that
                                                     one back without an attempt. "-" reads the lines from stdin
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
ap.add_argument('--batch', metavar='FILE', help='release every function the file lists, one "VA reason" a line, in one commit')
ap.add_argument('--untried', metavar='REASON', help='give it back unattempted (no attempt recorded; this chat is not handed it again)')
a = ap.parse_args()
who = settings()['name']

todo = {}       # va -> (reason, given back untried)
if a.batch:
    if a.va or a.all is not None or a.untried is not None:
        die('--batch takes the functions and their reasons from the file alone')
    for line in (sys.stdin if a.batch == '-' else open(a.batch)).read().splitlines():
        if not line.strip() or line.startswith('#'):
            continue
        va, _, why = line.strip().partition(' ')
        if not re.match(r'^(0x)?[0-9A-Fa-f]{9,16}$', va):
            die('not a "VA reason" line: ' + line[:100])
        if va_key(va) in todo:
            die('%s is listed twice' % va_key(va))
        untried = re.match(r'untried:\s*', why.strip())
        todo[va_key(va)] = (why.strip()[untried.end():] if untried else why.strip(), bool(untried))
elif a.all is not None:
    if not a.chat:
        die('--all needs --chat (or IBLIS_CHAT)')
    todo = {c['va']: (a.all.strip(), a.untried is not None) for c in my_claims(a.chat, who)}
elif a.va:
    if a.untried is not None and a.reason:
        die('one function at a time here: %r is not a reason beside --untried (several: --batch FILE)' % a.reason)
    todo = {va_key(a.va): ((a.untried if a.untried is not None else a.reason or '').strip(), a.untried is not None)}
else:
    die('give a VA and a reason, --batch FILE, or --chat <id> --all "<reason>"')
vas = list(todo)
for va, (reason, _) in todo.items():
    if len(reason) < 8:
        die('%s: a release needs a reason the next agent can use: what differs, where, what you tried' % va)
if not vas:
    die('nothing to release')

held = {c['va']: c for c in my_claims(None, who)}
for va in vas:
    if va not in held:
        die('%s is not claimed by %s' % (va, who))
    if a.chat and held[va].get('chat') != a.chat:
        die('%s is held by chat %s, not %s' % (va, held[va].get('chat'), a.chat))
    if not todo[va][1] and not this_attempt(va)['compiles']:
        die('%s was never compiled here: attempt it first (tools/match.py %s --scratch), or give it back with '
            '--untried "<why>"' % (va, va))

out = []


def apply():
    out.clear()
    for va in vas:
        if not os.path.exists(claim_file(va)):
            continue
        reason, untried = todo[va]
        if untried:
            held_by = json.load(open(claim_file(va))).get('chat') or a.chat
            os.remove(claim_file(va))
            record_untried(va, held_by, who, reason)   # not handed back to this chat (2026-12-20)
            out.append((va, None))
        else:
            out.append((va, release(va, reason, chat=a.chat, who=who)))


commit_and_push(['queue'], 'release %s: %s' % (', '.join(short(v) for v in vas)[:60], todo[vas[0]][0][:50]) if len(vas) == 1 else
                'release %d functions (%s .. %s)' % (len(vas), vas[0], vas[-1]), apply)
for va, e in out:
    if e is None:
        print('gave back %s (untried)' % va)
    else:
        print('released %s after %d compile(s), best %s%s' % (va, e['compiles'], e['distance'],
                                                              ' (new best source for the next agent)' if e.get('best') else ''))
