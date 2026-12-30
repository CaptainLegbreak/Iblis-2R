# d.py VA [FROM TO] | d.py VA re:PATTERN [ctx] : disassembly of a function, callees as addresses
import sys,re,json
sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import capstone
F={int(r[0],16):(r[1],r[3] if len(r)>3 else '') for r in json.load(open('/tmp/boardrepo/build/functions.json'))['functions']}
img=Image(settings()['image']); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); v=int(sys.argv[1],16)
n=F[v][0]; out=[]
for i in md.disasm(img.read(v-BASE,n),v):
    s='%x +%x %s %s'%(i.address,i.address-v,i.mnemonic,i.op_str); m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str)
    if m: s+='   ; %x'%(i.address+i.size+int(m.group(2),16)*(1 if m.group(1)=='+' else -1))
    out.append((i.address,s))
a=sys.argv[2:]
if a and a[0].startswith('re:'):
    c=int(a[1]) if len(a)>1 else 3; k=set()
    for j,(x,s) in enumerate(out):
        if re.search(a[0][3:],s): k|=set(range(max(0,j-c),min(len(out),j+c+1)))
    p=-1
    for j in sorted(k):
        if j!=p+1: print('  ...')
        print(out[j][1]); p=j
elif a: [print(s) for x,s in out if int(a[0],16)<=x<=int(a[1],16)]
else: print(hex(v),n); [print(s) for x,s in out]
