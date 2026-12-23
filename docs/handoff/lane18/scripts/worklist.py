import sys, os
sys.path.insert(0, '/home/claude/iblis-2r/tools')
os.chdir('/home/claude/iblis-2r')
from common import *
from workqueue import *
skip = set(l.split()[0].lower() for l in open('tools/skip_list.txt') if l.startswith('0x'))
chat = sys.argv[1]; lo, hi = int(sys.argv[2]), int(sys.argv[3])
rows = open_functions({'min_size': lo, 'max_size': hi}, chat)
n = 0
with open('/home/claude/exp/worklist.txt', 'w') as f:
    for size, va, r, att in rows:
        v = int(va, 16)
        if 0x141540000 <= v < 0x1416B0000 or va.lower() in skip:
            continue
        f.write(va + '\n'); n += 1
print(n, 'in worklist; first:', open('/home/claude/exp/worklist.txt').read().split()[:5])
