#!/usr/bin/env python3
"""Submit a matched function for verification.

  submit.py 0x14027EBF0          your last match.py result must be EQUAL for the current source
  submit.py VA VA ...            several in one commit: each is checked the same way; one that fails a check is
                                 reported and left out, the rest are submitted

Only a function your chat has claimed can be submitted; the chat is --chat or IBLIS_CHAT, as in claim.py. One the verifier
sent back is open again: claim it again first (claim.py --va).

Not EQUAL after your attempt? Release it instead (tools/release.py): another agent picks it up from your best.
"""
import argparse, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from workqueue import *
import ltcg, consistency, headers

ap = argparse.ArgumentParser()
ap.add_argument('va', nargs='+')
ap.add_argument('--chat', default=os.environ.get('IBLIS_CHAT'), help='your chat id (default: IBLIS_CHAT); a claim of another chat is refused')
a = ap.parse_args()


NOT_GAME_CODE = dict(middleware='library code', protected='anti-tamper code', missing='a page that is all zeros')


_REGISTRY = [None, None]     # build/registry.json with its (time, size), read again only when a pull brought a newer one


def disagreements(va, cand):
    """What the source says differently from the verified tree as it is now (build/registry.json): match.py checked it when it
    ran, but functions verified since may have settled a callee's prototype or taken a name."""
    try:
        st = os.stat(consistency.REGISTRY)
        stamp = (st.st_mtime_ns, st.st_size)
    except OSError:
        stamp = None
    if _REGISTRY[0] is None or _REGISTRY[1] != stamp:
        _REGISTRY[:] = [consistency.registry(), stamp]
    # the probe of a source match.py has just compared comes from its cache
    probed = headers.probe(open(cand, errors='replace').read(), tag='submit_' + short(va)) or []
    return consistency.check(cand, va, reg=_REGISTRY[0], probed=probed)


def check(va, queue=None, funcs=None):
    """The submission's last EQUAL result, or the reason it cannot be submitted. queue and funcs: queue_state() and
    functions(), when the caller has them."""
    marked = (functions() if funcs is None else funcs).get(va, {}).get('state')
    if marked in NOT_GAME_CODE:
        return None, ('%s is %s (build/functions.json), not a target: release it (tools/release.py %s --untried "%s"), or say '
                      'why the mark is wrong' % (va, NOT_GAME_CODE[marked], va, NOT_GAME_CODE[marked]))
    wd = os.path.join(WORK, short(va))
    cand = os.path.join(wd, 'candidate.cpp')
    if not os.path.exists(cand):
        return None, 'no %s' % os.path.relpath(cand, ROOT)
    last_p = os.path.join(wd, 'last_compare.json')
    last = json.load(open(last_p)) if os.path.exists(last_p) else {}
    if last.get('status') != 'EQUAL':
        return None, ('the last match.py result for %s is %s; submit only an EQUAL result (or release it: '
                      'tools/release.py)' % (va, last.get('status', 'missing')))
    if last.get('build') == 'ltcg':
        # match.py's link-time fallback (a38292f6ba) is not accepted: its do-nothing stubs let the linker drop
        # arguments nobody has checked (coordinator's decision, 2026-12-22)
        return None, ('%s matched only through the link-time fallback ("build": "ltcg"), which isn\'t accepted; rework '
                      'the source until the plain unit build is equal, or release it' % va)
    # read from the removal records against the table as it is now, so a result from an older match.py is held to it too
    open_entries = ltcg.unreviewed(last.get('ltcg') or [])
    if open_entries:
        return None, ('%s matches only with dropped arguments nobody has reviewed: %s. Report them (callee, argument counted '
                      'from 0, and this function) for the verifier\'s check; submit once they are in '
                      'build/ltcg_dropped_args.json' % (va, ', '.join('argument %d of %s' % (p, k) for k, p in open_entries)))
    if last.get('tls') and last.get('tls_unneeded') is not False:
        return None, ('%s is equal without the line "// iblis: tls:%s" too, or that wasn\'t checked: remove the line and run '
                      'tools/match.py %s again' % (va, last['tls'], va))
    held = (queue_state() if queue is None else queue).get(va, (None, {}))
    if held[0] in ('submitted', 'matched'):
        return None, '%s is already %s' % (va, held[0])
    if held[0] != 'claimed':
        return None, ('%s is not claimed: claim it first (tools/claim.py --chat <your chat> --va %s), then submit again; work/ is '
                      'kept' % (va, va))
    if held[1].get('contributor') != settings()['name'] or (a.chat and held[1].get('chat') != a.chat):
        return None, '%s is claimed by %s (chat %s), not by you%s: only the holder submits it' % (
            va, held[1].get('contributor'), held[1].get('chat'), ' (chat %s)' % a.chat if a.chat else '')
    if last.get('source_sha256') != sha256(cand):
        return None, 'candidate.cpp changed since the EQUAL run: run tools/match.py %s again' % va
    bad = disagreements(va, cand)
    if bad:
        return None, ('%s is equal, but its source disagrees with the verified tree as it is now:\n  %s\nFix the source, run '
                      'tools/match.py %s again, then submit' % (va, '\n  '.join(bad), va))
    return last, None


vas = list(dict.fromkeys(va_key(v) for v in a.va))
if len(vas) == 1:
    last, why = check(vas[0])
    if why:
        die(why)


def apply():
    # re-checked on every try: another contributor may have submitted one of these in the meantime
    done = []
    queue, funcs = queue_state(), functions()
    for va in vas:
        last, why = check(va, queue, funcs)
        if last:
            file_submission(va, result=last)
            done.append((va, last))
    return done


if len(vas) == 1:
    msg = 'submit %s %s' % (vas[0], (check(vas[0])[0] or {}).get('target', ''))
else:
    msg = 'submit %d functions (%s .. %s)' % (len(vas), vas[0], vas[-1])
done = commit_and_push(['queue'], msg, apply) or []
for va, last in done:
    print('submitted %s (%s); a verifier will recompile it' % (va, ', '.join(last.get('functions_verified', []))))
for va in vas:
    if va not in {d[0] for d in done}:
        print('not submitted: %s' % (check(va)[1] or 'already filed'), file=sys.stderr)
if len(vas) > 1:
    print('%d of %d submitted' % (len(done), len(vas)))
