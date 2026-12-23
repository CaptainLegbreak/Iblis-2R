# Compare image functions in a VA range with every function in the runtime libraries (relocation bytes masked).
import sys, os, json, collections
sys.path.insert(0, os.path.join(sys.argv[1], 'tools')); os.chdir(sys.argv[1])
from common import *
img = Image(settings()['image'])
lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
LIBS = sys.argv[4:]
idx = collections.defaultdict(list)   # length -> [(bytes, maskset, lib, obj, sym)]
for lib in LIBS:
    d = open(lib, 'rb').read(); o = 8; longn = b''
    while o + 60 <= len(d):
        h = d[o:o+60]; name = h[:16].decode('latin1').strip(); size = int(h[48:58]); body = d[o+60:o+60+size]
        nm = None
        if name == '//': longn = body
        elif name.startswith('/') and name[1:].rstrip('/').isdigit() and longn:
            off = int(name[1:].rstrip('/')); nm = longn[off:longn.index(b'\0', off)].decode('latin1').split('\\')[-1]
        elif not name.startswith('/'): nm = name.rstrip('/')
        o += 60 + size + (size & 1)
        if not nm or not body[:2] in (b'\x64\x86',): continue
        p = '/tmp/libcmp.obj'; open(p, 'wb').write(body)
        try: obj = Obj(p)
        except Exception: continue
        for s in obj.symbols.values():
            if s['type'] != 0x20 or s['sec'] <= 0 or s['value'] != 0: continue
            sec = obj.sections[s['sec'] - 1]; lb = sec['data']
            if not lb: continue
            m = set()
            for off2, i2, kind in sec['relocs']: m.update(range(off2, off2 + REL_SIZE.get(kind, 4)))
            idx[len(lb)].append((lb, m, os.path.basename(lib), nm, s['name']))
VAS = set(int(x, 16) for x in os.environ.get("VAS", "").split())
F = [r for r in json.load(open("build/functions.json"))["functions"] if ((int(r[0], 16) in VAS) if VAS else (lo <= int(r[0], 16) < hi))]
out = []
for r in F:
    va, n, state = int(r[0], 16), r[1], r[2]
    if not isinstance(n, int): continue
    b = img.read(va - 0x140000000, n)
    hits = [(lib, obj, sym) for lb, m, lib, obj, sym in idx.get(n, []) if all(i in m or lb[i] == b[i] for i in range(n))]
    syms = sorted(set(h[2] for h in hits))
    out.append((r[0], n, state, syms[:3], sorted(set(h[0] + ':' + h[1] for h in hits))[:3]))
json.dump(out, open(os.environ.get('OUT','/home/claude/libcmp/result.json'), 'w'), indent=0)
c = collections.Counter((o[2], bool(o[3])) for o in out)
print(len(out), dict(c))
