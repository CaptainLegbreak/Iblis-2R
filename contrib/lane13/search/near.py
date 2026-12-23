# near.py : for each open function the closest matched/submitted function by 5-gram overlap of normalized instructions
import sys,os,json,re,collections
sys.path.insert(0,'/home/claude/iblis-2r/tools')
from capstone import *
b=open('/root/image/d2r95032.pe','rb').read()
import struct
e=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,e+6)[0]; os_=struct.unpack_from('<H',b,e+20)[0]
S=[struct.unpack_from('<IIII',b,e+24+os_+40*i+8) for i in range(ns)]
def rd(va,n):
    r=va-0x140000000
    for vs,ra,rs,rp in S:
        if ra<=r<ra+max(vs,rs): return b[rp+r-ra:rp+r-ra+n]
F=json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']
Q='/home/claude/iblis-2r/queue/'
M=set(os.listdir(Q+'matched'))|set(os.listdir(Q+'submitted')); A=set(os.listdir(Q+'attempted')); CL={x[:9] for x in os.listdir(Q+'claimed')}
md=Cs(CS_ARCH_X86,CS_MODE_64); md.skipdata=True
R=re.compile(r'0x[0-9a-f]+')
def norm(va,n):
    T=[]
    for a,s,m,o in md.disasm_lite(rd(va,n),va):
        if m=='nop': continue
        if m=='call' or m[0]=='j': o='X' if o.startswith('0x') else o
        else:
            o=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]','[G]',o)
            o=re.sub(r'\b(r[sb]p) [+-] 0x[0-9a-f]+',r'\1+S',o)
            o=R.sub(lambda q:q[0] if len(q[0])<=4 else 'N',o)
        T.append(m+' '+o)
    return T
def pop(v): return '1407E2E00'<=v<'140818400' or '140EB0E20'<=v<'1410E74F0' or '140850000'<=v<'140860000' or '140920000'<=v<'1409D0000'
import multiprocessing as mp
def g(x):
    v,n=x; T=norm(int(v,16),n); return v,len(T),{hash(tuple(T[i:i+5]))&0xffffffffffff for i in range(max(1,len(T)-4))}
if __name__=='__main__':
    W=[]
    for f in F:
        v=f[0][-9:]; n=f[1]; st=f[2]
        if n<60 or n>6000: continue
        if v in M: W.append((v,n))
        elif st not in('middleware','protected','library','missing','handwritten') and v not in CL and not pop(v): W.append((v,n))
    print(len(W),collections.Counter(f[2] for f in F),file=sys.stderr)
    with mp.Pool(4) as p: X=p.map(g,W,chunksize=200)
    inv=collections.defaultdict(list); G={}
    for v,l,s in X:
        G[v]=(l,s)
        if v in M:
            for h in s: inv[h].append(v)
    out=[]
    for v,l,s in X:
        if v in M: continue
        c=collections.Counter()
        for h in s:
            L=inv.get(h,())
            if len(L)<=int(os.environ.get("CAP","60")):
                for m in L: c[m]+=1
        best=(0,)
        for m,k in c.most_common(5):
            q=len(s&G[m][1]); r=2*q/(len(s)+len(G[m][1])); best=max(best,(r,m))
        if best[0]>=float(os.environ.get("TH",".6")): out.append((round(best[0],3),v,l,best[1],'a' if v in A else '-'))
    out.sort(reverse=True)
    for o in out: print(*o)
