# every direct branch of every listed function (and of the code in the gaps) into a gap
import json,sys,bisect,collections,pickle
from concurrent.futures import ProcessPoolExecutor
import capstone
IMG='/root/img-filled/d2r95032.pe'
import struct
D=open(IMG,'rb').read(); B=0x140000000
pe=struct.unpack_from('<I',D,0x3c)[0];n=struct.unpack_from('<H',D,pe+6)[0];o=struct.unpack_from('<H',D,pe+20)[0]
SEC=[struct.unpack_from('<IIII',D,pe+24+o+40*i+8) for i in range(n)]
def off(r):
    for vs,va,rs,ro in SEC:
        if va<=r<va+max(vs,rs): return ro+r-va
J=json.load(open('/home/claude/iblis-2r/build/functions.json')); L=sorted([(int(e[0],16),e[1],e[2]) for e in J['functions']]+[(int(e[0],16),e[1],'f') for e in J['fragments']])
G=json.load(open('/root/sweep/gaps.json')); gs=[g[0] for g in G]
def ing(a):
    i=bisect.bisect_right(gs,a)-1; return i>=0 and a<G[i][0]+G[i][1]
def work(ch):
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.skipdata=True; out=[]
    for a,l,s in ch:
        for ad,sz,m,op in md.disasm_lite(D[off(a-B):off(a-B)+l],a):
            if (m[0]=='j' or m=='call') and op.startswith('0x'):
                t=int(op,16)
                if ing(t): out.append((t,m,ad,a,s))
            elif m=='lea' and 'rip' in op:
                sg=1 if '+' in op.split('rip')[1] else -1
                try: t=ad+sz+sg*int(op.split('rip')[1].strip(' +-]'),16)
                except ValueError: continue
                if ing(t): out.append((t,'lea',ad,a,s))
    return out
if __name__=='__main__':
    it=[(a,l,s) for a,l,s in L]+[(g[0],g[1],'gap') for g in G]
    ch=[it[i:i+400] for i in range(0,len(it),400)]; X=[]
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(work,ch): X+=r
    pickle.dump(X,open('/root/sweep/x.pkl','wb')); print(len(X),collections.Counter(m for _,m,_,_,_ in X).most_common(12), len({t for t,*_ in X}))
