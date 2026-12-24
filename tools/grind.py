#!/usr/bin/env python3
"""Tells a contributor's chat what to do next, so it never has to stop and ask.

  python tools/grind.py --chat <id>                one line, NEXT: <command>, after a table of what the chat holds
  python tools/grind.py --chat <id> --release-stuck   release every held function past its budget, with the last
                                                   compare as the reason (when you have no better reason to give)

Run it after every submit or release, and whenever you are unsure what to do. When the chat holds nothing, it claims
the next batch itself (claim.py; at most claim_size in build/config.json).

The cycle is claim, attempt, release: an agent gives each function a real attempt and then lets it go, so a function
one agent cannot crack gets fresh eyes instead of eating one agent's whole session. Compiles are not capped; the
budget below says when an attempt has had its fair share. A held function is past its budget when any of these holds
(compiles count --scratch ones too, from work/<VA>/tries.json, which match.py writes on every compile):
  - BUDGET_COMPILES compiles in all (+8 per KB over the first),
  - STALL_COMPILES compiles in a row without a new best (fewest differing bytes),
  - BUDGET_HOURS hours since its first compile (+0.5 per KB over the first, at most 4).
A function whose differing-byte count keeps shrinking is never stalled, only capped by the totals.
"""
import argparse, json, os, subprocess, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from workqueue import *

BUDGET_COMPILES = 30
STALL_COMPILES = 10
BUDGET_HOURS = 1.5


def budget(size):
    kb = max(0, size - 1024) / 1024.0
    return int(BUDGET_COMPILES + 8 * kb), min(4.0, BUDGET_HOURS + 0.5 * kb)


def assess(va, size=0):
    """(state, detail) for one held function."""
    wd = os.path.join(WORK, short(va))
    if not os.path.exists(os.path.join(wd, 'BRIEF.md')):
        return 'BRIEF', 'no brief yet'
    cand = os.path.join(wd, 'candidate.cpp')
    last = os.path.join(wd, 'last_compare.json')
    if os.path.exists(last) and os.path.exists(cand):
        lc = json.load(open(last))
        if lc.get('status') == 'EQUAL' and lc.get('source_sha256') == sha256(cand):
            return 'SUBMIT', 'EQUAL and logged'
    t = tries(va)
    if not t:
        return 'START', 'not compiled yet'
    if t[-1]['status'] == 'EQUAL':
        return 'LOG', 'EQUAL in scratch: run match.py without --scratch'
    if t[-1]['status'] == 'INCONSISTENT':
        return 'FIX', 'bytes equal; rename/retype what match.py lists (no budget for this)'
    best, since = None, 0
    for x in t:
        d = x.get('distance')
        if d is not None and (best is None or d < best):
            best, since = d, 0
        else:
            since += 1
    t0 = time.mktime(time.strptime(t[0]['time'], '%Y-%m-%d %H:%M:%S'))
    hours = (time.time() - t0) / 3600
    detail = '%d compiles, best: %s, %d since best, %.1f h' % (len(t), describe(best), since, hours)
    max_compiles, max_hours = budget(size)
    if len(t) >= max_compiles or since >= STALL_COMPILES or hours >= max_hours:
        return 'RELEASE', detail
    return 'WORK', detail


def describe(best):
    if best is None:
        return 'never compiled to an object'
    return 'size off by %d bytes' % (best - 1000) if best >= 1000 else '%d differing bytes' % best


def auto_reason(va):
    t = tries(va)
    last = t[-1]['first_problem'] if t else 'no compile'
    best = min((x['distance'] for x in t if x.get('distance') is not None), default=None)
    return ('budget spent after %d compiles (best: %s); last compare: %s'
            % (len(t), describe(best), last or (t[-1]['status'] if t else '')))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--chat', required=True)
    ap.add_argument('--release-stuck', action='store_true')
    ap.add_argument('--no-claim', action='store_true', help='do not claim the next batch when nothing is held')
    ap.add_argument('--codex', action='store_true', help='claim only Iblis-Codex-paired functions (1.14d game code)')
    ap.add_argument('--list', metavar='FILE', help='claim only VAs listed in FILE (one per line)')
    ap.add_argument('--module', help='claim only functions of this module (names.csv)')
    a = ap.parse_args()
    filt = (['--codex'] if a.codex else []) + (['--list', a.list] if a.list else []) + (['--module', a.module] if a.module else [])
    who = settings()['name']
    tools = os.path.dirname(os.path.abspath(__file__))

    held = my_claims(a.chat, who)
    if not held and not a.no_claim:
        print('nothing held: claiming the next batch')
        subprocess.call([sys.executable, '-I', os.path.join(tools, 'claim.py'), '--chat', a.chat] + filt)
        held = my_claims(a.chat, who)
        if not held:
            print('NEXT: the queue gave nothing this chat has not already tried: end the session (the work is done '
                  'for this chat id; a new chat id gets the functions this one released)')
            return
    if not held:
        print('NEXT: nothing held: python tools/claim.py --chat %s' % a.chat)
        return
    rows = [(c['va'], c.get('name', ''), c['size']) + assess(c['va'], c['size']) for c in held]
    if a.release_stuck:
        for va, name, size, state, detail in rows:
            if state == 'RELEASE':
                r = auto_reason(va)
                print('releasing %s: %s' % (va, r))
                subprocess.call([sys.executable, '-I', os.path.join(tools, 'release.py'), va, r, '--chat', a.chat])
        sys.argv = [sys.argv[0], '--chat', a.chat] + (['--no-claim'] if a.no_claim else []) + filt
        return main()

    print('held by %s (batch %s):' % (a.chat, held[0].get('batch', '?')))
    for va, name, size, state, detail in rows:
        n = len(queue_state().get(va, (None, {}))[1].get('history', []))
        print('  %-7s %s %5d B  %-36s %s%s' % (state, va, size, name[:36], detail,
                                             ', tried by %d before' % n if n else ''))
    order = ['SUBMIT', 'LOG', 'FIX', 'RELEASE', 'WORK', 'START', 'BRIEF']
    va, name, size, state, detail = sorted(rows, key=lambda r: (order.index(r[3]), r[2]))[0]
    cmd = {
        'SUBMIT': 'python tools/submit.py %s' % va,
        'LOG': 'python tools/match.py %s   (then submit.py if EQUAL)' % va,
        'FIX': 'fix the lines match.py lists, then  python tools/match.py %s' % va,
        'RELEASE': 'python tools/release.py %s "<what differs, where, and every idea you tried>" --chat %s   '
                   '(write longer findings in work/%s/NOTES.md first; no reason in mind: '
                   'python tools/grind.py --chat %s --release-stuck)' % (va, a.chat, short(va), a.chat),
        'WORK': 'keep working %s: new idea -> python tools/match.py %s --scratch' % (va, va),
        'START': 'read work/%s/BRIEF.md (and ATTEMPTS.md if there is one), write candidate.cpp (codex_convert.py first '
                 'if the brief has a Codex body), then python tools/match.py %s --scratch' % (short(va), va),
        'BRIEF': 'python tools/brief.py %s' % va,
    }[state]
    print('NEXT: ' + cmd)


if __name__ == '__main__':
    main()
