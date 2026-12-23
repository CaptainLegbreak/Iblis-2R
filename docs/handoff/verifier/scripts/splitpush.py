# splitpush.py ROOT COMMIT : push a verification commit in parts when the whole loses the push race: first the queue folders (the matches), then the generated files.
import subprocess, sys, os, re, tempfile
sys.path.append(os.path.dirname(os.path.abspath(__file__))); import racepush
PARTS = [('', ['queue', 'build/imports.json']), (' (names and prototypes)', ['build/registry.json', 'docs/CONSISTENCY.md', 'build/verified_state.json']),
         (' (struct members)', ['build/members.json', 'Source/Include/D2R/Structs.h']), (' (progress pages)', ['README.md', 'docs/index.html', 'docs/grid.svg'])]
def broken_header(root, c):
    """True when commit c's Structs.h names a namespace it does not declare (an alias copied from a candidate): it doesn't compile, so main keeps the last good one."""
    t = subprocess.run(['git', '-C', root, 'show', c + ':Source/Include/D2R/Structs.h'], capture_output=True, text=True).stdout
    return bool(re.search(r'^(?:using|typedef)\b[^\n]*\b(?:entt|std|rapidjson|google|Json)::', t, re.M))
def split(root, c, parts=PARTS, skip=()):
    """[commit per part], each on COMMIT's parent, together the whole commit."""
    def g(*a, env=None, inp=None): return subprocess.run(['git', '-C', root] + list(a), capture_output=True, text=True, env=env, input=inp, check=True).stdout
    par = c + '~1'; who = g('log', '-1', '--format=%an%n%ae%n%aI', c).split('\n'); msg = g('log', '-1', '--format=%B', c).rstrip('\n').split('\n', 1)
    changed = set(g('diff-tree', '-r', '--name-only', '--no-renames', par, c).splitlines()) - set(skip); out = []
    for label, paths in parts:
        idx = tempfile.mktemp(prefix='split-idx-'); env = dict(os.environ, GIT_INDEX_FILE=idx, GIT_AUTHOR_NAME=who[0], GIT_AUTHOR_EMAIL=who[1], GIT_AUTHOR_DATE=who[2])
        g('read-tree', par, env=env); lines = []
        mine = {f for f in changed if any(f == p or f.startswith(p + '/') for p in paths)}; changed -= mine
        if not mine: continue
        for l in g('diff-tree', '-r', '--no-renames', par, c).splitlines():
            meta, f = l.split('\t', 1); m = meta.split()
            if f in mine: lines.append('0 %s\t%s' % ('0' * 40, f) if m[4] == 'D' else '%s %s\t%s' % (m[1], m[3], f))
        g('update-index', '--index-info', env=env, inp='\n'.join(lines) + '\n'); tree = g('write-tree', env=env).strip(); os.remove(idx)
        out.append(g('commit-tree', tree, '-p', par, '-F', '-', env=env, inp='\n'.join([msg[0] + label] + msg[1:]) + '\n').strip())
    assert not changed, sorted(changed)[:5]
    return out
def recorded_by_others(root, c):
    """Queue files of commit c that belong to a function main has changed since c was made: another verifier (or the function's chat) got there first, so theirs stands."""
    g = lambda *a: subprocess.run(['git', '-C', root] + list(a), capture_output=True, text=True).stdout
    g('fetch', '-q', '--no-write-fetch-head', 'origin', '+refs/heads/main:refs/fastpush/main')
    base = g('merge-base', c, 'refs/fastpush/main').strip(); q = lambda a, b: g('diff-tree', '-r', '--name-only', '--no-renames', a, b, '--', 'queue').splitlines()
    va = lambda f: f.split('/')[2].split('.')[0] if f.count('/') >= 2 else f
    ours, theirs = q(c + '~1', c), {va(f) for f in q(base, 'refs/fastpush/main')}
    return [f for f in ours if va(f) in theirs]
def push(root, c, seconds=240, say=print):
    """The last commit on main once the matches are there, else None (nothing pushed)."""
    skip = []       # headers.py itself (b3bdac73c6) keeps the old Structs.h when the new one does not compile
    last = None
    for attempt in range(3):
        theirs = recorded_by_others(root, c)
        if theirs: say('splitpush: %d function(s) changed on main meanwhile, left as they are there: %s' % (len({f.split('/')[2] for f in theirs}), ' '.join(sorted({f.split('/')[2] for f in theirs})[:12])), flush=True)
        parts = split(root, c, skip=skip + theirs)
        last = racepush.push(root, split(root, c, [('', ['queue', 'build', 'docs', 'Source', 'README.md'])], skip + theirs)[0], 40, say)
        if last: return last
        last = racepush.push(root, parts[0], seconds, say)      # the matches first; a new overlap makes it try again without those
        if last: break
    if not last: return None
    missed = 0
    for p in parts[1:]:
        n = racepush.push(root, p, seconds, say); missed += not n; last = n or last
    if missed: say('splitpush: REBUILD: a part of the generated files did not land', flush=True); open('/home/claude/REBUILD', 'w').write(last)
    return last
if __name__ == '__main__':
    print(split(sys.argv[1], sys.argv[2])) if sys.argv[3:] == ['--dry'] else sys.exit(0 if push(sys.argv[1], sys.argv[2]) else 1)
