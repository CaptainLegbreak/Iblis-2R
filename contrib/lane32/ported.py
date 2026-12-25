"""Open functions whose source matched on build 95032 and was returned with a note when the project moved to 91923, closest first.
python contrib/lane32/ported.py [N]   prints size, address, area and what the judge said; most need one offset, size or text changed."""
import json, os, re, sys
sys.path.insert(0, 'tools')
import workqueue as w
fn, st, ar = w.functions(), w.queue_state(), w.areas()
name = {k[-9:]: k for k in fn}
out = []
for v in os.listdir('queue/attempted'):
    p = 'queue/attempted/%s/history.json' % v
    if v not in name or st.get(name[v], (0,))[0] != 'attempted' or not os.path.exists(p):
        continue
    t = open(p).read()
    k = t.find('ported from build 95032')
    if k < 0:
        continue
    t = t[t.find('change what differs:', k) + 21:][:900]
    near = [int(x) for x in re.findall(r': (\d+) byte\(s\) differ', t)]
    size = [abs(int(a) - int(b)) for a, b in re.findall(r'ours is (\d+) bytes, the original is (\d+)', t)]
    out.append((min(near) if near else 0 if 'is marked' in t or 'import' in t else 1000 + min(size or [999]), fn[name[v]]['size'], v, ar.get(name[v], '-'), t[:150].replace('\n', ' ')))
out.sort()
print(len(out), 'functions,', sum(x[1] for x in out), 'bytes')
for x in out[:int(sys.argv[1]) if len(sys.argv) > 1 else 60]:
    print(*x)
