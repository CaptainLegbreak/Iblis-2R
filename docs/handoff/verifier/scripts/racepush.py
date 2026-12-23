# racepush.py ROOT COMMIT [SECONDS] : like fastpush.py, but it watches origin/main all the time and starts a push the moment a new tip shows, without waiting for
# the push of the previous tip to fail. A batch takes about 2 s on the server and the other chats push every 2 to 3 s, so each push needs the whole gap.
# Only one can win: every other one is not a fast-forward and is refused.
import subprocess, sys, os, time, threading
sys.path.append(os.path.dirname(os.path.abspath(__file__))); import fastpush
def push(root, c, seconds=600, say=print):
    g = lambda *a, **k: subprocess.run(['git', '-C', root] + list(a), capture_output=True, text=True, **k)
    who = g('log', '-1', '--format=%an%n%ae%n%aI', c).stdout.split('\n'); msg = g('log', '-1', '--format=%B', c).stdout.rstrip('\n') + '\n'
    env = dict(os.environ, GIT_AUTHOR_NAME=who[0], GIT_AUTHOR_EMAIL=who[1], GIT_AUTHOR_DATE=who[2])
    g('fetch', '-q', '--no-write-fetch-head', 'origin', '+refs/heads/main:refs/fastpush/main'); fastpush.prepack(root, c)
    t0 = time.time(); won = []; threads = []; last = None; tips = 0; mine = set()
    def one(n):
        if not g('push', '-q', '--thin', 'origin', n + ':refs/heads/main').returncode: won.append(n)
    while not won and time.time() - t0 < seconds:
        if g('fetch', '-q', '--no-write-fetch-head', 'origin', '+refs/heads/main:refs/fastpush/main').returncode: time.sleep(0.5); continue
        tip = g('rev-parse', 'refs/fastpush/main').stdout.strip()
        if tip == last: time.sleep(0.1); continue
        if tip in mine: break     # one of ours landed
        last = tip; tips += 1
        m = g('-c', 'merge.renames=false', 'merge-tree', '--write-tree', '--merge-base=' + c + '~1', tip, c)
        if m.returncode: say('conflict on', tip[:10], m.stdout[-300:]); break
        tree = m.stdout.split()[0]
        if tree == g('rev-parse', tip + '^{tree}').stdout.strip(): won.append(tip); break     # there already
        n = g('commit-tree', tree, '-p', tip, '-F', '-', env=env, input=msg).stdout.strip()
        mine.add(n); t = threading.Thread(target=one, args=(n,)); t.start(); threads.append(t)
    for t in threads: t.join()
    say(('pushed ' + won[0][:10]) if won else 'gave up', 'after %d tips, %.0f s' % (tips, time.time() - t0), flush=True)
    return won[0] if won else None
if __name__ == '__main__': sys.exit(0 if push(sys.argv[1], sys.argv[2], int((sys.argv[3:] or ['600'])[0])) else 1)
