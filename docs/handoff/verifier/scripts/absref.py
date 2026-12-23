# Absolute 8-byte pointers to each callee in the image. The dump's pointers hold the runtime base (build/config.json runtime_base),
# not 0x140000000, so refscan.py's 'abs' search (which looks for the 0x14... value) can never find one. Also call/jmp/lea forms refscan skips.
import json, struct, sys, bisect
import re
root = sys.argv[1]
cfg = json.load(open(root + '/build/config.json'))['image']; RB = int(cfg['runtime_base'], 16)
f = open('/home/claude/image_filled/d2r95032.pe', 'rb').read()
pe = struct.unpack_from('<I', f, 0x3c)[0]; ns = struct.unpack_from('<H', f, pe + 6)[0]; osz = struct.unpack_from('<H', f, pe + 20)[0]
secs = [(f[o:o+8].rstrip(b'\0').decode(),) + struct.unpack_from('<IIII', f, o + 8) for o in (pe + 24 + osz + 40 * k for k in range(ns))]
vas = [int(a, 16) for a in sys.argv[2:]] or [int(k, 16) for k in json.load(open(root + '/build/ltcg_dropped_args.json'))['callees']]
want = {}
for v in vas: want[v - 0x140000000 + RB] = v; want[v] = v
out = {v: [] for v in vas}
for name, vs, va, rs, ro in secs:
    if name == '.text': continue
    for al in (0,):
        d = f[ro:ro + rs]; n = len(d) // 8
        for i, x in enumerate(struct.unpack('<%dQ' % n, d[:n * 8])):
            if x in want: out[want[x]].append('%s:%#x' % (name, 0x140000000 + va + 8 * i))
for v in vas:
    if out[v]: print(hex(v), len(out[v]), out[v][:5])
print(len(vas), 'checked,', sum(1 for v in vas if out[v]), 'with pointers')
