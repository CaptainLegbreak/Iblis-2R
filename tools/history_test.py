#!/usr/bin/env python3
"""Checks that one hand-written queue/attempted/<VA>/history.json can't stop every chat. Run after changing read_history() in
tools/common.py or a reader of these files.

A small repo of its own in a temp folder (as in batch_test.py); nothing touches this repo or GitHub. Its queue holds one attempt written
the tools' way, one that is a single record, one that is a list with a text in it, and one that isn't JSON.
1. read_history(): the list as it is, the single record as a list of one, the bad ones named once and read as far as they go; [] for no file.
2. claim.py claims, and the single record's function is claimed with its attempt still counted.
3. release.py adds to the single record: both attempts are there, in a list.
4. release.py on a file that isn't JSON: the new attempt is written as a list, and what stood there is kept in history.json.broken.
"""
import contextlib, io, json, os, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
from workqueue import NOT_TARGETS

CHAT = '2r-test'
top, fails = tempfile.mkdtemp(prefix='iblis-history-'), []
clone = os.path.join(top, 'clone')
RECORD = dict(chat='2r-hand', contributor='x', reason='written by hand', released='2026-12-23 09:31:57Z')


def tool(name, *args):
    r = subprocess.run([sys.executable, os.path.join(clone, 'tools', name)] + list(args), text=True, capture_output=True, cwd=clone,
                       env=dict(os.environ, IBLIS_CHAT=CHAT))
    return r.returncode, r.stdout + r.stderr


def at(va):
    return os.path.join(clone, 'queue', 'attempted', short(va), 'history.json')


try:
    st = queue_state()
    A, B, C, D = [v for v, e in sorted(functions().items()) if e['state'] not in NOT_TARGETS and v not in st][:4]
    remote = os.path.join(top, 'remote.git')
    subprocess.run(['git', 'init', '-q', '--bare', '-b', 'main', remote], check=True)
    subprocess.run(['git', 'clone', '-q', remote, clone], check=True, capture_output=True)
    for d in ('tools', 'build'):
        shutil.copytree(os.path.join(ROOT, d), os.path.join(clone, d), ignore=shutil.ignore_patterns('__pycache__', '*.obj'))
    for f in ('names.csv', 'README.md'):
        shutil.copy(os.path.join(ROOT, f), clone)
    for va, text in ((A, json.dumps([RECORD])), (B, json.dumps(RECORD)), (C, json.dumps([RECORD, 'a text'])), (D, '{"chat": ')):
        os.makedirs(os.path.dirname(at(va)))
        open(at(va), 'w').write(text)
    for c in (['checkout', '-qB', 'main'], ['config', 'user.name', 'test'], ['config', 'user.email', 'test@example.invalid'], ['add', '-A'], ['commit', '-qm', 'seed'],
              ['push', '-q', '-u', 'origin', 'main']):
        subprocess.run(['git', '-C', clone] + c, check=True, capture_output=True)

    # 1
    err = io.StringIO()
    with contextlib.redirect_stderr(err):
        for va, want in ((A, [RECORD]), (B, [RECORD]), (C, [RECORD]), (D, []), (C, [RECORD])):
            if read_history(at(va)) != want:
                fails.append('1: %s: %s' % (open(at(va)).read()[:40], read_history(at(va))))
        if read_history(at(A) + '.none') != []:
            fails.append('1: no file')
    if err.getvalue().count('warning') != 2:
        fails.append('1: warnings: %s' % err.getvalue())

    # 2
    code, out = tool('claim.py', '--chat', CHAT, '--va', B, D)
    if code or not all(os.path.exists(os.path.join(clone, 'queue', 'claimed', short(v) + '.json')) for v in (B, D)) or 'attempted 1 time(s)' not in out:
        fails.append('2: exit %d: %s' % (code, out[-600:]))

    # 3
    for v in (B, D):
        os.makedirs(os.path.join(clone, 'work', short(v)), exist_ok=True)
        json.dump([dict(status='DIFF', distance=5)], open(os.path.join(clone, 'work', short(v), 'tries.json'), 'w'))
    code, out = tool('release.py', B, 'the loop: tried locals')
    h = json.load(open(at(B)))
    if code or not isinstance(h, list) or h[:1] != [RECORD] or [x['reason'] for x in h] != ['written by hand', 'the loop: tried locals']:
        fails.append('3: exit %d: %s %s' % (code, h, out[-400:]))

    # 4
    code, out = tool('release.py', D, 'the loop: tried locals')
    if code or [x['reason'] for x in json.load(open(at(D)))] != ['the loop: tried locals'] or open(at(D) + '.broken').read() != '{"chat": ' or 'not a list of attempts' not in out:
        fails.append('4: exit %d: %s' % (code, out[-400:]))
finally:
    shutil.rmtree(top, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: a history.json written by hand is read as far as it goes, stops nobody and is never lost')
