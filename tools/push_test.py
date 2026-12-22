#!/usr/bin/env python3
"""Checks for common.commit_and_push when several clones push at once. Run after changing it or _push_replayed.

Works on a small repo of its own in a temp folder (a bare remote and clones); nothing touches this repo or GitHub.
1. Must pass: both sides rewrote the generated files. One replay pushes; the remote's copy of them stays; the queue
   change of both sides is there.
2. Must fail: the same queue file added by both, a file one side deleted and the other changed, a file changed where the
   other side moved it, and a README edit outside the key table. The replay refuses, the
   slower rebase after it too, and the remote is as it was. (A change the remote already has is no conflict.)
3. A whole commit_and_push after such a clash runs apply() again, which sees the other side's file and leaves it.
4. Three clones push 12 commits each at once, half of them rewriting the generated files as older clones still do: every
   file of every commit lands with the content its clone wrote.
5. The repo lock of a command that was killed is cleared; a running one's is kept.
"""
import json, os, shutil, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
KEY = 'intro\n<!-- key:start -->\n%s\n<!-- key:end -->\nend\n'


def sh(cwd, *cmd):
    r = subprocess.run(cmd, cwd=cwd, text=True, capture_output=True)
    if r.returncode:
        raise SystemExit('%s: %s' % (' '.join(cmd), r.stdout + r.stderr))
    return r.stdout


def write(clone, path, text):
    p = os.path.join(clone, path)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w').write(text)


def generated(clone, mark):
    for f in ('docs/index.html', 'docs/grid.svg'):
        write(clone, f, mark + '\n')
    write(clone, 'README.md', KEY % mark)


def worker(clone, name):
    """One contributor of check 4, in a process of its own: its clone's common.py."""
    sys.path.insert(0, os.path.join(clone, 'tools'))
    import common
    for k in range(12):
        def apply():
            write(clone, 'queue/claimed/%s%d.json' % (name, k), '%s %d\n' % (name, k))
            if k % 2:
                generated(clone, '%s%d' % (name, k))
        common.commit_and_push(['queue', 'docs', 'README.md'], '%s %d' % (name, k), apply)


if len(sys.argv) > 1:
    worker(*sys.argv[1:3])
    sys.exit()

top = tempfile.mkdtemp(prefix='iblis-push-')
fails = []
try:
    remote, seed = os.path.join(top, 'remote.git'), os.path.join(top, 'seed')
    sh(top, 'git', 'init', '-q', '--bare', '-b', 'main', remote)
    sh(top, 'git', 'init', '-q', '-b', 'main', seed)
    for f in ('tools/common.py', 'build/config.json'):
        os.makedirs(os.path.dirname(os.path.join(seed, f)), exist_ok=True)
        shutil.copy(os.path.join(HERE, '..', f), os.path.join(seed, f))
    write(seed, '.gitignore', '__pycache__/\n')
    generated(seed, 'start')
    for d in 'ABCD':
        write(seed, 'queue/attempted/%s/history.json' % d, ''.join('%s line %d\n' % (d, n) for n in range(40)))

    def identify(c):
        sh(c, 'git', 'config', 'user.name', 'test')
        sh(c, 'git', 'config', 'user.email', 'test@example.invalid')
    identify(seed)
    sh(seed, 'git', 'add', '-A')
    sh(seed, 'git', 'commit', '-qm', 'start')
    sh(seed, 'git', 'push', '-q', remote, 'main')
    clones = {}
    for n in ('x', 'y', 'z'):
        clones[n] = os.path.join(top, n)
        sh(top, 'git', 'clone', '-q', remote, clones[n])
        identify(clones[n])
    x, y = clones['x'], clones['y']
    sys.path.insert(0, os.path.join(x, 'tools'))
    import common                                   # x's own copy: its ROOT is the clone x

    def there(path):
        r = subprocess.run(['git', '-C', remote, 'show', 'main:' + path], text=True, capture_output=True)
        return None if r.returncode else r.stdout

    def clash(theirs, ours):
        """y commits and pushes theirs(); x, not having seen it, commits ours(). True when x's replay pushed."""
        for c in (x, y):
            sh(c, 'git', 'fetch', '-q')
            sh(c, 'git', 'reset', '-q', '--hard', 'origin/main')
        for c, change in ((y, theirs), (x, ours)):
            change(c)
            sh(c, 'git', 'add', '-A')
            sh(c, 'git', 'commit', '-qm', 'change')
        sh(y, 'git', 'push', '-q', 'origin', 'main')
        return common._push_replayed(tries=3)

    # 1
    def side(name):
        def change(c):
            write(c, 'queue/claimed/%s.json' % name, name)
            generated(c, name)
        return change
    if not clash(side('theirs'), side('ours')):
        fails.append('1: a clash in the generated files alone was not replayed')
    elif [there('queue/claimed/%s.json' % n) for n in ('theirs', 'ours')] != ['theirs', 'ours']:
        fails.append('1: a queue file is missing or changed')
    elif [there(f) for f in ('docs/grid.svg', 'docs/index.html', 'README.md')] != ['theirs\n'] * 2 + [KEY % 'theirs']:
        fails.append('1: the generated files are not the remote\'s copy')

    # 2
    def add(text):
        return lambda c: write(c, 'queue/claimed/same.json', text)

    def move(d):
        return lambda c: (os.makedirs(os.path.join(c, 'queue/submitted'), exist_ok=True),
                          shutil.move(os.path.join(c, 'queue/attempted', d), os.path.join(c, 'queue/submitted', d)))

    def edit(d):
        return lambda c: open(os.path.join(c, 'queue/attempted/%s/history.json' % d), 'a').write('one more line\n')

    def readme(text):
        return lambda c: (generated(c, text), write(c, 'README.md', (KEY % text).replace('intro', 'intro ' + text)))
    for name, theirs, ours in (
            ('the same file added by both', add('theirs'), add('ours')),
            ('deleted there, changed here', lambda c: shutil.rmtree(os.path.join(c, 'queue/attempted/A')), edit('A')),
            ('moved there, changed here', move('B'), edit('B')),
            ('changed there, moved here', edit('C'), move('C')),
            ('README edited by hand', readme('theirs'), readme('ours'))):
        went = clash(theirs, ours)
        if went:
            fails.append('2: %s: the replay pushed over it' % name)
        elif sh(remote, 'git', 'rev-parse', 'main') != sh(y, 'git', 'rev-parse', 'HEAD'):
            fails.append('2: %s: refused, but the remote moved' % name)
        else:
            mine = sh(x, 'git', 'rev-parse', 'HEAD')
            if common._replay_on_remote() or sh(x, 'git', 'rev-parse', 'HEAD') != mine:
                fails.append('2: %s: the rebase that comes next merged it' % name)

    # git's rename detection can pair one function's deleted notes with another's new ones: not a conflict (five functions' notes
    # with the same text, each side releasing or submitting its own)
    notes = ''.join('the same notes, line %d\n' % n for n in range(30))

    def both_ways(gone, new, extra):
        return lambda c: (shutil.rmtree(os.path.join(c, 'queue/attempted', gone)), write(c, 'queue/submitted/%s/NOTES.md' % new, notes + extra),
                          write(c, 'queue/attempted/%s/NOTES.md' % new, notes + extra + 'x\n'))
    sh(x, 'git', 'fetch', '-q')
    sh(x, 'git', 'reset', '-q', '--hard', 'origin/main')
    for d in 'EFGH':
        write(x, 'queue/attempted/%s/NOTES.md' % d, notes + d + '\n')
    sh(x, 'git', 'add', '-A')
    sh(x, 'git', 'commit', '-qm', 'notes')
    sh(x, 'git', 'push', '-q', 'origin', 'main')
    merged = common._merge_tree
    common._merge_tree = lambda *a: None            # as when git reports one: the paths alone then decide
    went = clash(both_ways('E', 'M', 'theirs\n'), both_ways('F', 'N', 'ours\n'))
    common._merge_tree = merged
    if not went:
        fails.append('2: the similar notes of unrelated functions were taken for a conflict')
    elif (there('queue/submitted/M/NOTES.md'), there('queue/submitted/N/NOTES.md'), there('queue/attempted/E/NOTES.md'),
          there('queue/attempted/F/NOTES.md'), there('queue/attempted/G/NOTES.md')) != (notes + 'theirs\n', notes + 'ours\n', None, None, notes + 'G\n'):
        fails.append('2: the similar notes of unrelated functions got mixed')
    # the same change already there (a push that landed although git reported a failure) is not a clash
    if not clash(side('twice'), side('twice')):
        fails.append('2: a change the remote already has was taken for a conflict')

    # 3
    sh(x, 'git', 'reset', '-q', '--hard', 'origin/main')
    sh(x, 'git', 'pull', '-q')
    runs = []

    def apply():
        runs.append(1)
        if len(runs) == 1:                          # the other side gets in between our pull and our push
            sh(y, 'git', 'pull', '-q')
            write(y, 'queue/claimed/late.json', 'theirs')
            generated(y, 'late')
            sh(y, 'git', 'add', '-A')
            sh(y, 'git', 'commit', '-qm', 'late')
            sh(y, 'git', 'push', '-q', 'origin', 'main')
        p = os.path.join(x, 'queue/claimed/late.json')
        if not os.path.exists(p):
            write(x, 'queue/claimed/late.json', 'ours')
        write(x, 'queue/claimed/mine.json', 'ours')
    common.commit_and_push(['queue'], 'late', apply)
    if (there('queue/claimed/late.json'), there('queue/claimed/mine.json')) != ('theirs', 'ours') or len(runs) < 2:
        fails.append('3: %r after %d run(s) of apply()' % ((there('queue/claimed/late.json'), there('queue/claimed/mine.json')), len(runs)))

    # 5
    lock = common.lock_path()
    for name, pid, taken in (('a killed command', subprocess.Popen(['true']), True), ('a running one', None, False)):
        if pid:
            pid.wait()
        os.mkdir(lock)
        open(os.path.join(lock, 'owner'), 'w').write('%d then\n' % (pid.pid if pid else os.getpid()))
        common._clear_dead_lock(lock)
        if os.path.isdir(lock) == taken:
            fails.append('5: the lock of %s was %s' % (name, 'kept' if taken else 'taken'))
        shutil.rmtree(lock, ignore_errors=True)

    # 4
    for c in clones.values():
        sh(c, 'git', 'fetch', '-q')
        sh(c, 'git', 'reset', '-q', '--hard', 'origin/main')
    t0 = time.time()
    procs = {n: subprocess.Popen([sys.executable, os.path.abspath(__file__), c, n], text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
             for n, c in clones.items()}
    for n, p in procs.items():
        out = p.communicate()[0]
        if p.returncode:
            fails.append('4: %s stopped: %s' % (n, out[-300:]))
    took = time.time() - t0
    lost = ['%s%d' % (n, k) for n in clones for k in range(12) if there('queue/claimed/%s%d.json' % (n, k)) != '%s %d\n' % (n, k)]
    if lost:
        fails.append('4: missing or changed: ' + ' '.join(lost))
finally:
    shutil.rmtree(top, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: generated files take the remote\'s copy, real conflicts are refused, 36 pushes from 3 clones all landed (%.0f s)' % took)
