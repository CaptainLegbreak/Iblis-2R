#!/usr/bin/env python3
"""Checks that claim.py, submit.py and release.py take several functions in one commit and one push. Run after changing one.

A small repo of its own in a temp folder (a bare remote and one clone, with this repo's tools and lists and an empty queue);
nothing touches this repo or GitHub.
1. claim.py --va A B C ...: one commit; a function that is already matched, one that is library code and one that isn't a
   function are named and left out.
2. submit.py A B: one commit. Must be left out, with the others submitted: a source changed since its EQUAL result.
3. release.py --batch FILE: one commit, each function with its own reason, one given back untried.
4. Must be refused, with nothing changed: a batch line with no reason, a function listed twice, one the chat doesn't hold,
   and two functions beside --untried.
"""
import glob, json, os, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import *
from workqueue import NOT_TARGETS

CHAT = '2r-test'
top, fails = tempfile.mkdtemp(prefix='iblis-batch-'), []
clone = os.path.join(top, 'clone')


def git_in(*args):
    r = subprocess.run(['git', '-C', clone] + list(args), text=True, capture_output=True)
    if r.returncode:
        raise SystemExit(r.stderr)
    return r.stdout


def tool(name, *args):
    """Run a tool of the clone. (exit code, output, commits it pushed)."""
    before = git_in('rev-list', '--count', 'origin/main')
    r = subprocess.run([sys.executable, os.path.join(clone, 'tools', name), *args], cwd=clone, text=True, capture_output=True,
                       env=dict(os.environ, IBLIS_CHAT=CHAT))
    git_in('fetch', '-q')
    return r.returncode, r.stdout + r.stderr, int(git_in('rev-list', '--count', 'origin/main')) - int(before)


def state(folder, va):
    return os.path.exists(os.path.join(clone, 'queue', folder, short(va) + ('.json' if folder in ('claimed', 'untried') else '')))


try:
    os.makedirs(os.path.join(clone, 'build'))
    shutil.copytree(HERE, os.path.join(clone, 'tools'), ignore=shutil.ignore_patterns('__pycache__'))
    for f in glob.glob(os.path.join(ROOT, 'build', '*.json')) + [os.path.join(ROOT, 'names.csv')]:
        if os.path.basename(f) not in ('registry.json', 'members.json', 'proto_names.json', 'd2r93847.json', 'd2r93847_compiled.json'):
            shutil.copy(f, os.path.join(clone, os.path.relpath(f, ROOT)))
    open(os.path.join(clone, '.gitignore'), 'w').write('__pycache__/\nwork/\n')
    funcs = functions()
    A, B, C, D, E, DONE = [va for va, f in funcs.items() if f['state'] not in NOT_TARGETS][:6]
    LIB = next(va for va, f in funcs.items() if f['state'] == 'middleware')
    NONE = '0x00000001DEADBEEF'
    os.makedirs(os.path.join(clone, 'queue', 'matched', short(DONE)))
    json.dump(dict(status='MATCHED'), open(os.path.join(clone, 'queue', 'matched', short(DONE), 'result.json'), 'w'))
    subprocess.run(['git', 'init', '-q', '--bare', '-b', 'main', os.path.join(top, 'remote.git')], check=True)
    subprocess.run(['git', 'init', '-q', '-b', 'main', clone], check=True)
    git_in('config', 'user.name', 'test')
    git_in('config', 'user.email', 'test@example.invalid')
    git_in('remote', 'add', 'origin', os.path.join(top, 'remote.git'))
    git_in('add', '-A')
    git_in('commit', '-qm', 'start')
    git_in('push', '-q', '-u', 'origin', 'main')

    # 1
    code, out, pushed = tool('claim.py', '--va', A, B, C, D, DONE, LIB, NONE)
    if code or pushed != 1 or not all(state('claimed', v) for v in (A, B, C, D)) or state('claimed', DONE) or state('claimed', LIB):
        fails.append('1: exit %d, %d commit(s): %s' % (code, pushed, out[-400:]))
    for want in ('left out: %s is not open (matched)' % DONE, 'left out: %s is middleware' % LIB, 'left out: %s is not a function' % NONE):
        if want not in out:
            fails.append('1: the output lacks "%s"' % want)

    # 2: D's source changes after its result
    for v in (A, B, C, D):
        wd = os.path.join(clone, 'work', short(v))
        os.makedirs(wd, exist_ok=True)
        src = os.path.join(wd, 'candidate.cpp')
        open(src, 'w').write('// %s\n' % v)
        json.dump(dict(status='EQUAL', build='unit', source_sha256=sha256(src)), open(os.path.join(wd, 'last_compare.json'), 'w'))
        json.dump([dict(status='DIFF', distance=5)], open(os.path.join(wd, 'tries.json'), 'w'))
    open(os.path.join(clone, 'work', short(D), 'candidate.cpp'), 'a').write('// changed\n')
    code, out, pushed = tool('submit.py', A, B, D)
    if code or pushed != 1 or not all(state('submitted', v) for v in (A, B)) or state('submitted', D) or not state('claimed', D) \
            or 'changed since the EQUAL run' not in out:
        fails.append('2: exit %d, %d commit(s): %s' % (code, pushed, out[-400:]))

    # 4
    listed = os.path.join(top, 'releases.txt')
    for name, text, want in (('no reason', C + '\n', 'needs a reason'), ('listed twice', '%s one good reason\n%s another good reason\n' % (C, C), 'listed twice'),
                             ('not held', '%s one good reason\n%s another good reason\n' % (C, E), 'is not claimed by')):
        open(listed, 'w').write(text)
        code, out, pushed = tool('release.py', '--batch', listed)
        if not code or pushed or want not in out or not state('claimed', C):
            fails.append('4: %s: exit %d, %d commit(s): %s' % (name, code, pushed, out[-300:]))
    code, out, pushed = tool('release.py', C, D, '--untried', 'one good reason')
    if not code or pushed or not state('claimed', C) or not state('claimed', D):
        fails.append('4: two functions beside --untried: exit %d, %d commit(s): %s' % (code, pushed, out[-300:]))

    # 3
    open(listed, 'w').write('# a comment\n%s registers of the loop: tried locals\n\n%s untried: not my kind of function\n' % (C, D))
    code, out, pushed = tool('release.py', '--batch', listed)
    hist = os.path.join(clone, 'queue', 'attempted', short(C), 'history.json')
    if code or pushed != 1 or state('claimed', C) or state('claimed', D) or not state('untried', D) or state('attempted', D) \
            or not os.path.exists(hist) or json.load(open(hist))[-1]['reason'] != 'registers of the loop: tried locals':
        fails.append('3: exit %d, %d commit(s): %s' % (code, pushed, out[-400:]))
finally:
    shutil.rmtree(top, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: several functions claimed, submitted and released with one commit each; bad batches change nothing')
