import sys; sys.path.insert(0,'/tmp/ob/tools'); import os; os.chdir('/tmp/ob')
from common import *
import capstone,json,collections
from multiprocessing import Pool
img=Image(settings()['image']); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
W=set(int(x,16) for x in sys.argv[1:])
F=[(int(x[0],16),x[1]) for x in json.load(open('/tmp/boardrepo/build/functions.json'))['functions'] if x[1] and x[2] not in('middleware','protected','missing')]
def f(t):
    a,n=t; b=img.read(a-BASE,n)
    if b'\x00\x15\x00\x00' not in b: return []
    I=list(md.disasm(b,a)); o=[]
    for k,i in enumerate(I):
        if i.mnemonic=='mov' and i.op_str.endswith('+ 0x1500]') and 'qword' in i.op_str:
            r=i.op_str.split(',')[0]; m='dword ptr [%s]'%r
            for j in range(k+1,min(k+14,len(I)-2)):
                if I[j].mnemonic in('call','ret'): break
                if I[j].op_str.endswith(m):
                    nx=[(x.mnemonic,x.op_str) for x in I[j:j+3]]
                    kind='cmp,jump,second load' if I[j].mnemonic=='cmp' and I[j+1].mnemonic.startswith('j') and I[j+2].mnemonic=='mov' and I[j+2].op_str.endswith(m) else 'cmp,cmov' if any(x.mnemonic.startswith('cmov') for x in I[j:j+3]) else 'other'
                    o.append((a,i.address,kind,nx)); break
    return o
if __name__=='__main__':
    c=collections.Counter(); w={}
    with Pool(4) as P:
        for r in P.imap_unordered(f,F,chunksize=300):
            for a,s,k,nx in r:
                c[k]+=1; 
                if a in W: w.setdefault(a,[]).append(k)
                if k=='other' and c[k]<5: print(hex(a),hex(s),nx)
    print(c); print({hex(a):k for a,k in w.items()}); print('none found:',[hex(a) for a in W-set(w)])
