import json,re,sys
sys.path.insert(0,'/root/scripts'); import scanmem as M
r=json.load(open('/root/sweep/gaprows.json')); c=[x for x in r if x[2]=='code' and not x[3].startswith('ptr')]
F={int(e[0],16):(e[1],e[2]) for e in json.load(open('build/functions.json'))['functions']}
import collections
print(collections.Counter(x[3] for x in c).most_common(12))
for a in (0x140e2cca0,0x140e32080,0x140e27880,0x140e2da90,0x14130f360): print(hex(a),F.get(a))
