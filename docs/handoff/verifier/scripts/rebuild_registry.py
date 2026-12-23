# rebuild_registry.py ROOT : ROOT is the loop's own clean clone: rebuild build/registry.json and docs/CONSISTENCY.md from main as it is now, and push them if they changed
import subprocess, sys, os
root = sys.argv[1]; sys.path.insert(0, os.path.join(root, 'tools')); os.chdir(root)
g = lambda *a: subprocess.run(['git', '-C', root] + list(a), capture_output=True, text=True)
g('fetch', '-q', 'origin', 'main'); g('reset', '-q', '--hard', 'origin/main')
import consistency; consistency.build()
if not g('status', '--short', '--', 'build/registry.json', 'docs/CONSISTENCY.md').stdout.strip(): print('rebuild: nothing to change'); sys.exit(0)
g('add', 'build/registry.json', 'docs/CONSISTENCY.md'); g('commit', '-q', '-m', 'Rebuild build/registry.json and docs/CONSISTENCY.md from every recorded match')
sys.path.append('/home/claude/scripts'); import racepush
n = racepush.push(root, g('rev-parse', 'HEAD').stdout.strip(), 60); print('rebuild:', n or 'did not land; the next batch does it'); g('fetch', '-q', 'origin', 'main'); g('reset', '-q', '--hard', 'origin/main')
