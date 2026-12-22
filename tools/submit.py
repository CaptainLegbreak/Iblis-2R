#!/usr/bin/env python3
"""Submit a matched function for verification.

  submit.py 0x14027EBF0          your last match.py result must be EQUAL for the current source
  submit.py VA VA ...            several in one commit: each is checked the same way; one that fails a check is
                                 reported and left out, the rest are submitted

Not EQUAL after your attempt? Release it instead (tools/release.py): another agent picks it up from your best.
"""
import argparse, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from workqueue import *

ap = argparse.ArgumentParser()
ap.add_argument('va', nargs='+')
a = ap.parse_args()


def check(va):
    """The submission's last EQUAL result, or the reason it cannot be submitted."""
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
    held = queue_state().get(va, (None, {}))
    if held[0] == 'claimed' and held[1].get('contributor') != settings()['name']:
        return None, '%s is claimed by %s (chat %s): only the holder submits it' % (va, held[1].get('contributor'), held[1].get('chat'))
    if held[0] in ('submitted', 'matched'):
        return None, '%s is already %s' % (va, held[0])
    if last.get('source_sha256') != sha256(cand):
        return None, 'candidate.cpp changed since the EQUAL run: run tools/match.py %s again' % va
    return last, None


vas = list(dict.fromkeys(va_key(v) for v in a.va))
if len(vas) == 1:
    last, why = check(vas[0])
    if why:
        die(why)


def apply():
    # re-checked on every try: another contributor may have submitted one of these in the meantime
    done = []
    for va in vas:
        last, why = check(va)
        if last:
            file_submission(va, result=last)
            done.append((va, last))
    if done:
        regenerate_grid()
    return done


if len(vas) == 1:
    msg = 'submit %s %s' % (vas[0], (check(vas[0])[0] or {}).get('target', ''))
else:
    msg = 'submit %d functions (%s .. %s)' % (len(vas), vas[0], vas[-1])
done = commit_and_push(['queue', 'docs', 'README.md'], msg, apply) or []
for va, last in done:
    print('submitted %s (%s); a verifier will recompile it' % (va, ', '.join(last.get('functions_verified', []))))
for va in vas:
    if va not in {d[0] for d in done}:
        print('not submitted: %s' % (check(va)[1] or 'already filed'), file=sys.stderr)
if len(vas) > 1:
    print('%d of %d submitted' % (len(done), len(vas)))
