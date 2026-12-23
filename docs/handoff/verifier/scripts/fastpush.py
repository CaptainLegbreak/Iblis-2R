# fastpush.py ROOT COMMIT : put one commit on top of whatever origin/main is now and push it, retrying at once when another chat got in first.
# The same replay as common._push_replayed (merge-tree, commit-tree, push), with fewer git calls between the fetch and the push, and the commit's
# objects packed as deltas beforehand, so each push only streams them. Working tree and branches untouched.
import subprocess, sys, os, time
def prepack(root, c):
    base = subprocess.run(['git', '-C', root, 'merge-base', c, 'refs/fastpush/main'], capture_output=True, text=True).stdout.strip()
    p = subprocess.run(['git', '-C', root, 'pack-objects', '--thin', '--revs', '--stdout', '--delta-base-offset', '-q'], input=('%s\n^%s\n' % (c, base)).encode(), capture_output=True).stdout
    subprocess.run(['git', '-C', root, 'index-pack', '--stdin', '--fix-thin'], input=p, capture_output=True)
def push(root, c, tries=120, say=print):
    g = lambda *a, **k: subprocess.run(['git', '-C', root] + list(a), capture_output=True, text=True, **k)
    who = g('log', '-1', '--format=%an%n%ae%n%aI', c).stdout.split('\n'); msg = g('log', '-1', '--format=%B', c).stdout.rstrip('\n') + '\n'
    env = dict(os.environ, GIT_AUTHOR_NAME=who[0], GIT_AUTHOR_EMAIL=who[1], GIT_AUTHOR_DATE=who[2])
    fetch = lambda: g('fetch', '-q', '--no-write-fetch-head', 'origin', '+refs/heads/main:refs/fastpush/main').returncode
    fetch(); prepack(root, c)
    t0 = time.time()
    for k in range(tries):
        a = time.time()
        if fetch(): time.sleep(1); continue
        tip = g('rev-parse', 'refs/fastpush/main').stdout.strip()
        m = g('-c', 'merge.renames=false', 'merge-tree', '--write-tree', '--merge-base=' + c + '~1', tip, c)
        if m.returncode: say('conflict on', tip[:10], m.stdout[-300:]); return None
        if m.stdout.split()[0] == g('rev-parse', tip + '^{tree}').stdout.strip():
            say('already there', tip[:10]); return tip
        n = g('commit-tree', m.stdout.split()[0], '-p', tip, '-F', '-', env=env, input=msg)
        if n.returncode: say(n.stderr); return None
        n = n.stdout.strip(); b = time.time()
        r = g('push', '-q', '--thin', 'origin', n + ':refs/heads/main')
        if not r.returncode:
            say('pushed', n[:10], 'on try', k + 1, 'after %.0f s' % (time.time() - t0), flush=True); return n
        say('try %d: %.1f s to the push, push %.1f s, %s' % (k + 1, b - a, time.time() - b, ' '.join(r.stderr.split())[-160:]), flush=True)
    say('gave up'); return None
if __name__ == '__main__': sys.exit(0 if push(sys.argv[1], sys.argv[2]) else 1)
