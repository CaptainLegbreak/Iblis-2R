#!/usr/bin/env python3
"""Build build/callgraph.json: which functions each function calls directly (owner side, after survey.py).

  callgraph.py                    from the image in ~/.iblis-2r.json
  callgraph.py --image PATH       from another copy of the same build (only the code is read; any layout works)

For every function in build/functions.json (fragments included with their root) it decodes the code and records each
direct `call rel32` and each `jmp rel32` that lands on another function's start (a tail call). The file holds
addresses only, no bytes: {"callees": {VA: [VA, ...]}}, VAs as in functions.json, and the SHA-256 of the file read.

What it cannot see: a callee that LTCG inlined leaves no call behind. Those are exactly the bodies agents need, so the
queue (workqueue.py) uses this graph to hand out callees before their callers, and to favour functions called from
many places, which are the ones the linker was most likely to inline elsewhere.
"""
import argparse, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--image', help='image to read (default: "image" in ~/.iblis-2r.json)')
a = ap.parse_args()

try:
    import capstone
except ImportError:
    die('callgraph.py needs capstone: pip install capstone')

image_path = a.image or settings()['image']
img = Image(image_path)
data = json.load(open(os.path.join(ROOT, 'build', 'functions.json')))
starts = {int(e[0], 16) for e in data['functions']}
pieces = {}
for e in data['functions']:
    pieces.setdefault(e[0], []).append((int(e[0], 16), e[1]))
for va, n, root in data.get('fragments', []):
    pieces.setdefault(root, []).append((int(va, 16), n))

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
callees, total = {}, 0
for root, parts in pieces.items():
    me = int(root, 16)
    out = set()
    for va, n in parts:
        code = img.read(va - BASE, n)
        for ins in md.disasm(code, va):
            if ins.mnemonic not in ('call', 'jmp') or ins.size != 5 or code[ins.address - va] not in (0xE8, 0xE9):
                continue
            t = int(ins.op_str, 16)
            if t in starts and t != me:
                out.add(t)
    if out:
        callees[root] = sorted('0x%016X' % t for t in out)
        total += len(out)

path = os.path.join(ROOT, 'build', 'callgraph.json')
with open(path, 'w') as f:
    json.dump({'note': 'Direct calls and tail calls between function starts (tools/callgraph.py). Inlined callees '
                       'leave no call and are not listed.',
               'read_from_sha256': sha256(image_path), 'callees': callees}, f, separators=(',', ':'), sort_keys=True)
print('%d functions call %d distinct callees in all: %s' % (len(callees), total, os.path.relpath(path, ROOT)))
