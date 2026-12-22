#!/usr/bin/env python3
"""Checks of what submit.py refuses. Run after changing tools/ltcg.py's tables, match.py's dropped-argument pass or
submit.py's checks.

The unit is 0x1400CDBC0, verified with reviewed entries. Its tables are swapped for temporary ones, nothing in build/
is touched.
1. With the reviewed table: EQUAL, nothing reported as not reviewed, and submit.py's check takes it.
2. Must fail: the same entries moved from the reviewed table to the proved one. Still EQUAL, but the output and the result
   name each callee with the argument counted from 0, and submit.py's check refuses it with the same names.
3. submit.py refuses (2) from the removal records alone, as an older match.py wrote them, and takes a result with none.
4. An equal result for a function that build/functions.json marks as library, anti-tamper or missing code is refused,
   with the way out; any other state is taken ("stub" there only means a known source file with a placeholder name).
5. Only the chat that holds the claim submits: unclaimed, given back, sent back by the verifier, held by another chat or
   another contributor, submitted and verified are refused with the reason; a claim made again after a send-back and a
   rework's claim are taken, and so is the contributor's own claim when the chat id isn't given. The states come from
   queue_state() on a queue folder of the test's own.
6. The source is held to the verified tree as it is now, not as it was when match.py ran: a callee whose verified
   definition has another prototype since, and a definition by a name that another verified function took since, are
   refused with match.py's message; the unchanged registry, and a line with `// iblis: differs <reason>`, are taken.
"""
import json, os, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import common, ltcg, match as M

VA = '1400CDBC0'
fails = []
tmp = tempfile.mkdtemp()
img = Image(settings()['image'])
cand = os.path.join(tmp, 'candidate.cpp')
shutil.copyfile(os.path.join(ROOT, 'queue', 'matched', VA, 'candidate.cpp'), cand)

sys.argv = ['submit.py', '0x0', '--chat', '2r-test']   # submit.py parses its arguments when its definitions load
src = open(os.path.join(HERE, 'submit.py')).read()
ns = {'__file__': os.path.join(HERE, 'submit.py')}
exec(compile(src[:src.index('vas = list(dict.fromkeys')], 'submit.py', 'exec'), ns)


CHAT = ns['a'].chat
MINE = ('claimed', dict(contributor=settings()['name'], chat=CHAT))


def submits(res, state=None, held=MINE):
    """submit.py's check of a function held as `held` whose last result is `res`: (accepted, reason)."""
    va = '0x00000001DEADBEE0'
    wd = os.path.join(WORK, short(va))
    os.makedirs(wd, exist_ok=True)
    try:
        shutil.copyfile(cand, os.path.join(wd, 'candidate.cpp'))
        json.dump(res, open(os.path.join(wd, 'last_compare.json'), 'w'))
        last, why = ns['check'](va, {va: held} if held else {}, {va: dict(state=state)})
        return bool(last), why or ''
    finally:
        shutil.rmtree(wd)


# the unit's own view of its callees, whatever has been verified since: the tests are about submit.py, not this unit
import consistency
REAL_REGISTRY = consistency.REGISTRY
reg = json.load(open(REAL_REGISTRY))
for x in consistency.declarations(cand):
    if x['va'] in reg['functions']:
        reg['functions'][x['va']].update(name=x['name'], proto=x['proto'])
consistency.REGISTRY = os.path.join(tmp, 'registry.json')
json.dump(reg, open(consistency.REGISTRY, 'w'))

res = M.run(VA, cand, img, log=False)
if res['status'] != 'EQUAL' or not res['ltcg'] or res.get('ltcg_unreviewed') or any('NOT REVIEWED' in n for n in res['compared']):
    fails.append('1: expected EQUAL on reviewed entries alone, got %s %r %r' % (res['status'], res['problems'], res.get('ltcg_unreviewed')))
if not submits(res)[0]:
    fails.append('1: submit.py refused reviewed entries: ' + submits(res)[1])
used = {(r['callee'], r['argument'] - 1) for r in res['ltcg']}

real, proved = json.load(open(ltcg.TABLE)), json.load(open(ltcg.PROVED))
for k in {k for k, _ in used}:
    e = next(x for x in real['callees'] if va_key(x) == k)
    proved['callees'][e] = real['callees'].pop(e)['dropped']
saved = ltcg.TABLE, ltcg.PROVED
ltcg.TABLE, ltcg.PROVED = os.path.join(tmp, 'dropped.json'), os.path.join(tmp, 'proved.json')
json.dump(real, open(ltcg.TABLE, 'w'))
json.dump(proved, open(ltcg.PROVED, 'w'))
try:
    res2 = M.run(VA, cand, img, log=False)
    named = {(u['callee'], u['argument0']) for u in res2.get('ltcg_unreviewed', [])}
    if res2['status'] != 'EQUAL' or named != used:
        fails.append('2: expected EQUAL naming %r as not reviewed, got %s %r' % (used, res2['status'], named))
    said = '\n'.join(res2['compared'])
    ok, why = submits(res2)
    if ok:
        fails.append('2: submit.py took a match on unreviewed entries')
    for k, p in used:
        if 'NOT REVIEWED: this match drops argument %d (counted from 0) of %s' % (p, k) not in said:
            fails.append('2: match.py does not name argument %d of %s' % (p, k))
        if 'argument %d of %s' % (p, k) not in why:
            fails.append('2: submit.py does not name argument %d of %s: %s' % (p, k, why))
    old = {k: v for k, v in res2.items() if k != 'ltcg_unreviewed'}
    if submits(old)[0]:
        fails.append('3: submit.py took a result without the new field')
    if not submits(dict(old, ltcg=[]))[0]:
        fails.append('3: submit.py refused a match with no dropped argument')
    clean = dict(old, ltcg=[])
    for state in ('middleware', 'protected', 'missing'):
        ok, why = submits(clean, state)
        if ok or 'not a target' not in why or 'release.py' not in why:
            fails.append('4: a %s function: %r %s' % (state, ok, why))
    for state in ('unattributed', 'named_unfiled', 'stub', 'reconstructed'):
        if not submits(clean, state)[0]:
            fails.append('4: a %s function was refused: %s' % (state, submits(clean, state)[1]))

    # 5: the queue folders as the tools leave them
    va, f = '0x00000001DEADBEE0', short('0x00000001DEADBEE0')

    def put(q, path, value):
        os.makedirs(os.path.dirname(os.path.join(q, path)), exist_ok=True)
        json.dump(value, open(os.path.join(q, path), 'w'))
    claim = dict(va=va, **MINE[1])
    back = ('attempted/%s/history.json' % f, [dict(chat=CHAT, reason='verifier (x) could not reproduce the submission')])
    done = ('matched/%s/result.json' % f, dict(status='MATCHED'))
    held_by = 'claimed/%s.json' % f
    for name, entries, chat, want in (
            ('unclaimed', [], CHAT, 'is not claimed: claim it first'),
            ('unclaimed, no chat id', [], None, 'is not claimed: claim it first'),
            ('sent back by the verifier', [back], CHAT, 'is not claimed: claim it first'),
            ('sent back, then claimed again', [back, (held_by, claim)], CHAT, None),
            ('claimed', [(held_by, claim)], CHAT, None),
            ('claimed, no chat id', [(held_by, claim)], None, None),
            ('rework of a verified one', [done, (held_by, dict(claim, via='rework'))], CHAT, None),
            ('claimed by another chat', [(held_by, dict(claim, chat='2r-else'))], CHAT, 'only the holder'),
            ('claimed by another contributor', [(held_by, dict(claim, contributor='someone else'))], None, 'only the holder'),
            ('submitted', [('submitted/%s/result.json' % f, {})], CHAT, 'is already submitted'),
            ('verified', [done], CHAT, 'is already matched')):
        q = tempfile.mkdtemp(dir=tmp)
        for path, value in entries:
            put(q, path, value)
        real_q, common.Q = common.Q, q
        try:
            held = common.queue_state().get(va)
        finally:
            common.Q = real_q
        ns['a'].chat = chat
        ok, why = submits(clean, held=held)
        if ok != (want is None) or (want or '') not in why:
            fails.append('5: %s: %s %s' % (name, 'taken' if ok else 'refused', why))

    # 6: a registry that changed after the match
    ns['a'].chat = CHAT
    real_reg, real_cand = consistency.REGISTRY, open(cand).read()
    seen = consistency.declarations(cand)
    callee = next(x for x in seen if x['kind'] == 'func' and not x['member'] and not x['differs']
                  and consistency.registry()['functions'].get(x['va'], {}).get('proto'))
    own = next(x for x in seen if x['kind'] == 'def' and x['va'] == va_key(int(VA, 16)))

    def with_registry(change, line=None):
        reg = json.load(open(real_reg))
        change(reg)
        consistency.REGISTRY = os.path.join(tmp, 'registry_%d.json' % len(os.listdir(tmp)))
        json.dump(reg, open(consistency.REGISTRY, 'w'))
        lines = real_cand.split('\n')
        if line:
            lines.insert(callee['line'], line)
        open(cand, 'w').write('\n'.join(lines))
        try:
            return submits(dict(clean, source_sha256=sha256(cand)))
        finally:
            consistency.REGISTRY = real_reg
            open(cand, 'w').write(real_cand)

    def other_proto(reg):
        reg['functions'][callee['va']].update(proto='float(double,double,double)', source='definition in ' + callee['va'])

    def name_taken(reg):
        reg['functions']['0x00000001DEADBEF0'] = dict(name=own['name'], proto=None, source='', text='')
    placeholder, consistency.placeholder = consistency.placeholder, lambda n: n != own['name'] and placeholder(n)
    try:
        for name, change, line, want in (
                ('nothing changed', lambda reg: None, None, None),
                ('a callee has another prototype', other_proto, None, 'is declared %s here but float(double,double,double)' % callee['proto']),
                ('the same, with a reason', other_proto, '// iblis: differs this unit passes its own view', None),
                ('the name is taken', name_taken, None, 'is already the name of 0x00000001DEADBEF0'),
                ('back to the real one', lambda reg: None, None, None)):
            ok, why = with_registry(change, line)
            if ok != (want is None) or (want or '') not in why:
                fails.append('6: %s: %s %s' % (name, 'taken' if ok else 'refused', why))
    finally:
        consistency.placeholder = placeholder
finally:
    ltcg.TABLE, ltcg.PROVED = saved
    consistency.REGISTRY = REAL_REGISTRY
    shutil.rmtree(tmp)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: reviewed entries submit; unreviewed ones, functions that are not targets, ones the chat does not '
      'hold and sources that disagree with the verified tree are refused')
