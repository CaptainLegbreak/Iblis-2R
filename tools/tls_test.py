#!/usr/bin/env python3
"""Checks of the line  // iblis: tls:exe  (/GA for one unit: unit_tls and tls_refusal in tools/common.py, equal_without_tls in
tools/match.py, the check in tools/submit.py). Run after changing any of them, or tools/pgo.py.

1. Without the line nothing changes: no switch is added, and the compiler is started with the same arguments as before.
2. 0x140132DA0 is EQUAL with the line and a DIFF without it. The result carries the label, and the logged run says the
   line is needed.
3. The guard read isn't rewritten twice: with the line, a type-id function (0x1406F5680) is EQUAL with its initialiser
   moved inline and nothing else, no folded index and no stores put in another order. It is EQUAL without the line too:
   the logged run says so.
4. Must fail: 0x1406707C0 with the line. Its image has the order the link gave it, which only the folded index explains; the
   line must not bring that tolerance along.
5. Refused, one unit at a time and without ending the process: another value, two values, the line in a unit that reads
   nothing thread-local, and an object that still reads _tls_index.
6. submit.py takes a result whose line is needed and refuses one whose line isn't, or wasn't checked.
7. verify.py's own compare (check() there) asks again: it accepts 0x140132DA0 and rejects 0x1406F5680 with the line, and a unit
   that can't be compared without it. It accepts 0x1406F5680 without the line, and asks nothing then.
"""
import json, os, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
import common, match

LINE = '// iblis: tls:exe\n'
tmp, fails, img = tempfile.mkdtemp(prefix='iblis-tls-test-'), [], Image(settings()['image'])
needs = open(os.path.join(HERE, 'match_tests', 'tls_140132DA0.cpp')).read()
type_id, order = (open(os.path.join(ROOT, 'queue', 'matched', v, 'candidate.cpp')).read() for v in ('1406F5680', '1406707C0'))
PLAIN = 'int g_n;   // 0x0000000141D68288\n// 0x0000000140000000\nint f() { return 1; }\n'


def write(source, name='candidate.cpp'):
    p = os.path.join(tmp, name)
    open(p, 'w').write(source)
    return p


def run(va, source, needed=False):
    """The result of a compare that isn't logged; `needed`: with the question the logged run asks."""
    p = write(source)
    save, match.save_attempt = match.save_attempt, lambda va, res: None
    try:
        return match.run_build(va_key(va), p, img, needed, 'unit')
    finally:
        match.save_attempt = save


def switches(source):
    """The arguments the compiler would be started with for `source`."""
    seen = []
    real, common.run_cl = common.run_cl, lambda srcs, out, extra: (seen.append(list(extra)), (1, ''))[1]
    try:
        compile_unit(write(source), os.path.join(tmp, 'x.obj'))
    finally:
        common.run_cl = real
    return seen


assert needs.startswith(LINE)
try:
    # 1
    if '/GA' in flags():
        fails.append('1: /GA is a project flag')
    for head, want in (('', []), ('// iblis: std:c++17\n', ['/std:c++17']), ('// iblis: eh:sc\n// iblis: fp:fast\n', ['/EHsc', '/fp:fast']),
                       ('// the line is iblis: tls:exe\n', []), (LINE, ['/GA']), ('// iblis: std:c++17\n' + LINE, ['/std:c++17', '/GA'])):
        got = switches(head + PLAIN)
        if got != [want]:
            fails.append('1: %r gives %s, expected %s' % (head, got, want))

    # 2
    r = run('140132DA0', needs, True)
    if r['status'] != 'EQUAL' or r['tls'] != 'exe' or r['tls_unneeded'] is not False or not any('/GA' in n for n in r['compared']):
        fails.append('2: with the line: %s %s %s %s' % (r['status'], r.get('tls'), r.get('tls_unneeded'), r['problems'][:1]))
    good = r
    r = run('140132DA0', needs.replace(LINE, ''))
    if r['status'] != 'DIFF' or r['tls'] is not None or r['tls_unneeded'] is not None:
        fails.append('2: without the line: %s %s' % (r['status'], r.get('tls')))
    left = [f for f in os.listdir(tmp) if f.startswith('without_tls')]
    if left:
        fails.append('2: left behind: %s' % left)

    # 3
    r = run('1406F5680', LINE + type_id, True)
    if r['status'] != 'EQUAL' or len(r['pgo']) != 1 or 'initialiser' not in r['pgo'][0]:
        fails.append('3: %s, layout changes %s, %s' % (r['status'], r.get('pgo'), r['problems'][:1]))
    if r.get('tls_unneeded') is not True:
        fails.append('3: the line was called needed')
    spare = r

    # 4
    r = run('1406707C0', order)
    if r['status'] != 'EQUAL':
        fails.append('4: 0x1406707C0 is %s without the line: this case shows nothing' % r['status'])
    r = run('1406707C0', LINE + order)
    if r['status'] != 'DIFF' or any('_tls_index' in p or "image's order" in p for p in r['problems']):
        fails.append('4: %s %s' % (r['status'], r['problems'][:2]))

    # 5
    for what, source, want, said in (('another value', needs.replace('tls:exe', 'tls:dll'), 'COMPILE_ERROR', 'not one of the accepted models'),
                                     ('two values', '// iblis: tls:dll\n' + needs, 'COMPILE_ERROR', 'not one of the accepted models'),
                                     ('nothing thread-local', LINE + PLAIN, 'REJECTED', 'does nothing here')):
        r = run('140000000' if 'thread' in what else '140132DA0', source)
        if r['status'] != want or said not in r['problems'][0]:
            fails.append('5: %s: %s %s' % (what, r['status'], r['problems'][:1]))
    p = write(needs.replace(LINE, ''), 'reads.cpp')
    ok, out = compile_unit(p, p[:-4] + '.obj')
    why = tls_refusal(write(needs), Obj(p[:-4] + '.obj'))
    if 'still reads _tls_index' not in (why or ''):
        fails.append('5: an object with the index: %s' % why)

    # 6
    sys.argv = ['submit.py', '0x0', '--chat', '2r-test']
    src = open(os.path.join(HERE, 'submit.py')).read()
    ns = {'__file__': os.path.join(HERE, 'submit.py')}
    exec(compile(src[:src.index('vas = list(dict.fromkeys')], 'submit.py', 'exec'), ns)
    ns['disagreements'] = lambda va, cand: []

    def submits(res, source):
        va = '0x00000001DEADBEE4'
        wd = os.path.join(WORK, short(va))
        os.makedirs(wd)
        try:
            open(os.path.join(wd, 'candidate.cpp'), 'w').write(source)
            json.dump(dict(res, source_sha256=sha256(os.path.join(wd, 'candidate.cpp'))), open(os.path.join(wd, 'last_compare.json'), 'w'))
            return ns['check'](va, {va: ('claimed', dict(contributor=settings()['name'], chat='2r-test'))}, {va: dict(state=None)})[1]
        finally:
            shutil.rmtree(wd)
    for what, res, source, want in (('needed', good, needs, None), ('not needed', spare, LINE + type_id, 'remove the line'),
                                    ('not checked', dict(good, tls_unneeded=None), needs, 'remove the line')):
        why = submits(res, source)
        if (why is not None) != (want is not None) or want and want not in why:
            fails.append('6: %s: %s' % (what, why))

    # 7
    src = open(os.path.join(HERE, 'verify.py')).read()
    ns = dict(os=os, shutil=shutil, match=match, short=short, img=img, sub=os.path.join(tmp, 'submitted'), WORK=tmp)
    exec(compile(src[src.index('def check(va):'):src.index('results = {}')], 'verify.py', 'exec'), ns)

    def verdict(va, source):
        os.makedirs(os.path.join(ns['sub'], short(va)), exist_ok=True)
        open(os.path.join(ns['sub'], short(va), 'candidate.cpp'), 'w').write(source)
        return ns['check'](va)[1]
    asked, real = [], match.equal_without_tls
    match.equal_without_tls = lambda *x: asked.append(x[0]) or real(*x)
    try:
        for what, va, source, want, said in (('needed', '0x0000000140132DA0', needs, 'EQUAL', ''),
                                             ('not needed', '0x00000001406F5680', LINE + type_id, 'REJECTED', 'remove it'),
                                             ('no line', '0x00000001406F5680', type_id, 'EQUAL', '')):
            r = verdict(va, source)
            if r['status'] != want or said not in (r['problems'] or [''])[0]:
                fails.append('7: %s: %s %s' % (what, r['status'], r['problems'][:1]))
        if len(asked) != 2:
            fails.append('7: asked %d times, expected 2: %s' % (len(asked), asked))
        match.equal_without_tls = lambda *x: None
        r = verdict('0x0000000140132DA0', needs)
        if r['status'] != 'REJECTED' or 'could not tell' not in r['problems'][0]:
            fails.append('7: not comparable without the line: %s %s' % (r['status'], r['problems'][:1]))
    finally:
        match.equal_without_tls = real
finally:
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: the line tls:exe is /GA for its own unit, is not folded twice, and is refused where it does nothing')
