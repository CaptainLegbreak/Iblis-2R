#!/usr/bin/env python3
"""Verifier side: recompile every submission on this machine and accept or reject it.

  verify.py              every VA in queue/submitted/
  verify.py 0x14034B440  one of them

Accepted: moved to queue/matched/<VA>/, with the functions it verified (the target and any lambda or helper the
compiler made for it). Rejected: back to the pool through queue/attempted/<VA>/, with the verifier's first problem as
the reason and the submitted source as the next agent's starting point.
The grid is regenerated and everything is committed in one push.

Shared files guard: the files every contributor's results depend on (tools/, Source/Include/, build/config.json,
build/toolchain.sha256, build/library_functions.json) are hashed into
build/verified_state.json at each verification. If any changed since, verify.py lists them with the commits and
authors that changed them and stops; review the changes, then run again with --accept-shared-changes.
"""
import subprocess, argparse, json, os, shutil, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from workqueue import *
import match

ap = argparse.ArgumentParser()
ap.add_argument('va', nargs='?')
ap.add_argument('--accept-shared-changes', action='store_true', help='you reviewed the listed changes to shared files')
ap.add_argument('--limit', type=int, help='verify at most this many submissions this run (oldest VA first), then commit')
ap.add_argument('--newest', action='store_true', help='newest VA first (a second verifier works the other end of the queue '
                'from one going oldest first, so the two do not collide)')
ap.add_argument('--skip-headers', action='store_true', help='leave Structs.h and build/members.json as they are (regenerating them '
                'reprobes every verified unit, slow on a machine without the probe cache); another verifier run regenerates them')
ap.add_argument('--jobs', type=int, default=1, help='compile this many submissions at once')
ap.add_argument('--hold', nargs='+', default=[], metavar='VA', help='leave these submissions in the queue unjudged this run (say why '
                'in docs/notes): ones that only match with something the owner refused, or whose chat still has names to fix')
a = ap.parse_args()

_cfg = json.load(open(os.path.join(ROOT, 'build', 'config.json')))
_who = settings().get('name', '')
if _who not in _cfg.get('verifiers', []):
    die('verify.py is the owner\'s step: %r is not in build/config.json "verifiers". Contributors submit with '
        'tools/submit.py; the owner verifies.' % _who)

GUARDED = ['tools', 'Source/Include', 'build/config.json', 'build/toolchain.sha256', 'build/library_functions.json']
STATE = os.path.join(ROOT, 'build', 'verified_state.json')


def guarded_hashes():
    out = {}
    for g in GUARDED:
        p = os.path.join(ROOT, g)
        files = [p] if os.path.isfile(p) else [os.path.join(r, f) for r, _, fs in os.walk(p) for f in fs
                                                if '__pycache__' not in r and not f.endswith('.pyc')]
        for f in sorted(files):
            out[os.path.relpath(f, ROOT).replace(os.sep, '/')] = sha256(f)
    return out


now = guarded_hashes()
before = json.load(open(STATE))['files'] if os.path.exists(STATE) else None
if before is not None:
    changed = sorted(set(now) ^ set(before) | {f for f in now if f in before and now[f] != before[f]})
    if changed and not a.accept_shared_changes:
        print('Shared files changed since the last verification:')
        for f in changed:
            log = git('log', '--format=  %h %an <%ae> %ad %s', '--date=short', '-n', '5', '--', f, check=False).stdout.rstrip()
            print(' ' + f + ('  (deleted)' if f not in now else '  (new)' if f not in before else ''))
            print(log or '   (not committed yet)')
        die('review these changes (git show <commit>), then run verify.py again with --accept-shared-changes')
s = settings()
img = Image(s['image'])
sub = os.path.join(Q, 'submitted')
todo = [va_key(a.va)] if a.va else sorted(va_key(f) for f in (os.listdir(sub) if os.path.isdir(sub) else []) if os.path.isdir(os.path.join(sub, f)))
held = {va_key(v) for v in a.hold}
todo = [v for v in todo if v not in held]
if not todo:
    if before is None or a.accept_shared_changes:
        json.dump(dict(verifier=s['name'], time=time.strftime('%Y-%m-%d %H:%M:%S'), files=now), open(STATE, 'w'), indent=1)
        commit_and_push(['build/verified_state.json'], 'verify: record the shared files', lambda: None)
        print('shared files recorded in build/verified_state.json')
    print('nothing submitted')
    sys.exit(0)

if a.newest:
    todo = todo[::-1]
if a.limit:
    todo = todo[:a.limit]


def check(va):
    d = os.path.join(sub, short(va))
    tmp = os.path.join(WORK, '_verify', short(va))
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(tmp)
    shutil.copy(os.path.join(d, 'candidate.cpp'), tmp)
    try:
        r = match.run_verifier(va, os.path.join(tmp, 'candidate.cpp'), img)
    except Exception as e:          # a tool error is a rejection with the reason, not a crash of the whole run
        r = dict(status='ERROR', problems=['verifier error: %s' % e])
    shutil.rmtree(tmp, ignore_errors=True)
    return va, r


results = {}
if a.jobs > 1:
    import multiprocessing
    with multiprocessing.get_context('fork').Pool(a.jobs) as pool:
        for va, r in pool.imap_unordered(check, todo):
            results[va] = r
            print('%s %s %s' % (va, r['status'], (r['problems'] or [''])[0][:120]), flush=True)
else:
    for va in todo:
        va, r = check(va)
        results[va] = r
        print('%s %s %s' % (va, r['status'], (r['problems'] or [''])[0][:120]), flush=True)

def merge_rework(d, dst, prev):
    if os.path.isdir(dst) and os.path.exists(os.path.join(dst, 'result.json')):
        # a verified rework: the new source replaces the old one, but the match keeps its first contributor, chat
        # and verification; the rework is credited in `reworks`, and the source it replaced is kept beside it
        old = json.load(open(os.path.join(dst, 'result.json')))
        entry = {k: prev.get(k) for k in ('contributor', 'chat', 'verified', 'verifier', 'cl', 'functions_verified')}
        n = len(old.get('reworks', [])) + 1
        if os.path.exists(os.path.join(dst, 'candidate.cpp')):
            shutil.copy(os.path.join(dst, 'candidate.cpp'), os.path.join(d, 'previous%d.cpp' % n))
            entry['replaced'] = 'previous%d.cpp' % n
        for f in os.listdir(dst):                       # earlier reworks' replaced sources
            if f.startswith('previous') and f.endswith('.cpp') and not os.path.exists(os.path.join(d, f)):
                shutil.copy(os.path.join(dst, f), os.path.join(d, f))
        merged = dict(old)
        for k in ('functions_verified', 'restored', 'cl', 'imports'):   # what describes the source now in place
            if k in prev:
                merged[k] = prev[k]
        merged['status'] = 'MATCHED'
        merged['reworks'] = old.get('reworks', []) + [entry]
        prev = merged
    return prev


def apply():
    ij = os.path.join(ROOT, 'build', 'imports.json')
    imports = json.load(open(ij)) if os.path.exists(ij) else None
    for va, r in results.items():
        d = os.path.join(sub, short(va))
        if not os.path.isdir(d):
            continue
        prev = json.load(open(os.path.join(d, 'result.json')))
        if r['status'] == 'EQUAL' and imports is not None and r.get('imports'):
            # names for unnamed import slots: accepted unless another submission of this run named them otherwise
            named = imports['named']
            clash = [(n, v) for n, v in r['imports'].items()
                     if (named.get(v, n) != n) or any(k != v and x == n for k, x in named.items())]
            if clash:
                r = dict(r, status='IMPORT_CLASH', problems=['import names clash with ones accepted earlier in this run: ' +
                                                             ', '.join('%s=%s (slot is %s)' % (n, v, named.get(v, '?'))
                                                                       for n, v in clash)])
            else:
                for n, v in r['imports'].items():
                    named[v] = n
        if r['status'] == 'EQUAL':
            prev.update(status='MATCHED', functions_verified=r['functions_verified'], verifier=s['name'],
                        restored=[{k: v for k, v in x.items() if k != 'ours'} for x in r.get('restored', [])],
                        verified=time.strftime('%Y-%m-%d %H:%M:%S'), cl=r['cl'])
            dst = os.path.join(Q, 'matched', short(va))
        elif os.path.isdir(os.path.join(Q, 'matched', short(va))):
            # a rejected rework: the verified source stays; the submission is dropped (its reason is printed above)
            shutil.rmtree(d)
            continue
        else:
            # rejected: back to the pool as an attempt, with the verifier's reason, for the next agent
            ad = os.path.join(Q, 'attempted', short(va))
            os.makedirs(ad, exist_ok=True)
            hp = os.path.join(ad, 'history.json')
            hist = read_history(hp, keep=True) or prev.get('history', [])
            hist.append(dict(chat=prev.get('chat'), contributor=prev.get('contributor'), claimed='',
                             released=time.strftime('%Y-%m-%d %H:%M:%S'), compiles=prev.get('attempts', 0),
                             distance=None, last_problem=(r['problems'] or [r['status']])[0][:300],
                             reason='verifier (%s) could not reproduce the submission' % s['name']))
            json.dump(hist, open(hp, 'w'), indent=1)
            shutil.copy(os.path.join(d, 'candidate.cpp'), os.path.join(ad, 'best.cpp'))
            shutil.rmtree(d)
            continue
        if r.get('imports'):
            prev['imports'] = r['imports']
        prev = merge_rework(d, dst, prev)
        json.dump(prev, open(os.path.join(d, 'result.json'), 'w'), indent=1)
        if os.path.isdir(dst):
            shutil.rmtree(dst)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.move(d, dst)
    if imports is not None:
        imports['named'] = dict(sorted(imports['named'].items()))
        json.dump(imports, open(ij, 'w'), indent=1)
    if ok_any():
        # the tree the next candidates are checked against: members, then names and prototypes
        if not a.skip_headers:
            header = 'Source/Include/D2R/Structs.h'
            if subprocess.call([sys.executable, '-I', os.path.join(ROOT, 'tools', 'headers.py')]):
                # the matches stand; only the header waits, and the one in the repo is the last that compiled
                git('checkout', '-q', 'HEAD', '--', header)
                print('%s was NOT regenerated (headers.py failed, see above): this recording keeps the old one' % header,
                      file=sys.stderr)
        import consistency
        consistency.build()
    json.dump(dict(verifier=s['name'], time=time.strftime('%Y-%m-%d %H:%M:%S'), files=guarded_hashes()),
              open(STATE, 'w'), indent=1)
    # only here: claims, submissions and releases leave the grid alone (three generated files that every commit rewrote
    # made every pair of pushes conflict). A push that meets another rewrite of it keeps the remote's
    regenerate_grid()


def ok_any():
    return any(r['status'] == 'EQUAL' for r in results.values())


ok = sum(r['status'] == 'EQUAL' for r in results.values())
commit_and_push(['queue', 'README.md', *GENERATED, 'docs/CONSISTENCY.md', 'build/verified_state.json', 'build/registry.json', 'build/members.json',
                 *(['build/imports.json'] if os.path.exists(os.path.join(ROOT, 'build', 'imports.json')) else []),
                 'Source/Include/D2R/Structs.h'],
                'verify: %d matched, %d rejected' % (ok, len(results) - ok), apply, tries=40)
print('%d matched, %d rejected' % (ok, len(results) - ok))
