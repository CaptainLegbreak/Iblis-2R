# Compare common.markers() old vs new on every candidate/best source in the queue; report changed or added refs.
import sys, os, importlib.util, glob, json
root = sys.argv[1]; sys.path.insert(0, os.path.join(root, 'tools')); os.chdir(root)
def load(p, n):
    s = importlib.util.spec_from_file_location(n, p); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); return m
old = load(os.path.join(root,'tools','_mk_old.py'), 'cold'); new = load(os.path.join(root,'tools','_mk_new.py'), 'cnew')
files = sorted(glob.glob('queue/matched/*/candidate.cpp') + glob.glob('queue/submitted/*/candidate.cpp') + glob.glob('queue/attempted/*/best.cpp'))
part, parts = map(int, sys.argv[2].split('/'))
files = files[part::parts]
changed = []; added = []; warn = 0; err = 0
for f in files:
    try:
        do, ro = old.markers(f); dn, rn = new.markers(f)
    except Exception as e:
        err += 1; continue
    warn += len(new.MARKER_WARNINGS)
    if do != dn: changed.append((f, 'defs differ'))
    for k, v in ro.items():
        if k in rn and rn[k] != v: changed.append((f, k, hex(v), hex(rn[k])))
        if k not in rn: changed.append((f, 'lost', k, hex(v)))
    for k, v in rn.items():
        if k not in ro: added.append((f, k, hex(v)))
json.dump(dict(n=len(files), changed=changed, added=added, warn=warn, err=err), open('/tmp/mk/out_%d.json' % part, 'w'))
print(len(files), 'changed', len(changed), 'added', len(added), 'warn', warn, 'err', err)
