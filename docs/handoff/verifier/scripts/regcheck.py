# regcheck.py ROOT [REF ...] : is build/registry.json whole at REF (default HEAD)? Every function recorded in queue/matched that a whole registry can hold must be in it. Read only.
import json, subprocess, sys, os
root = sys.argv[1]; refs = sys.argv[2:] or ['HEAD']
g = lambda *a: subprocess.run(['git', '-C', root] + list(a), capture_output=True).stdout
BASE = {int(x, 16) for x in open('/mnt/project-files/d2r/verifier/registry_never.txt').read().split()}
for ref in refs:
    raw = g('show', ref + ':build/registry.json'); f = {int(k, 16) for k in json.loads(raw)['functions']}
    m = {int(x.split('/')[-1], 16) for x in g('ls-tree', '--name-only', ref, 'queue/matched/').decode().split() if not x.endswith('.gitkeep')}
    # compiler-made destructors and the like have no prototype: a whole registry never holds them (baseline: a full rebuild, 08:46 UTC Dec 22)
    miss = sorted(x for x in m - f - BASE if b'vdtor:' not in g('show', '%s:queue/matched/%X/candidate.cpp' % (ref, x))); print('registry at', ref[:12] + ':', len(f), 'entries;', len(miss), 'of', len(m), 'recorded functions not in it', ['%X' % x for x in miss[:4]], 'CRLF' if b'\r' in raw else '')
