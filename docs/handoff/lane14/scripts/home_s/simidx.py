import sys,os,pickle,re,json
sys.path.insert(0,'/home/claude/s')
import vt
from capstone import *
from multiprocessing import Pool
fs=[(int(e[0],16),e[1],e[2]) for e in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']]
R=re.compile(r'\b(r[a-z0-9]+|e[a-z]{2}|[a-d][lhx]|[sd]il?|[sb]pl?)\b')
def cls(m):
    r=m.group(1)
    if r in('rsp','esp'): return 'S'
    if r in ('rbp',): return 'Q'
    if r.startswith('r') and r[-1] in 'dwb' : return {'d':'D','w':'W','b':'B'}[r[-1]]
    if r.startswith('r'): return 'Q'
    if r.startswith('e'): return 'D'
    if len(r)==2 and r[1]=='x': return 'W'
    return 'B'
def f(e):
    va,n,_=e
    md=Cs(CS_ARCH_X86,CS_MODE_64)
    o=vt.off(va); T=[]; C=[]
    for a,s,m,op in md.disasm_lite(vt.d[o:o+n],va):
        if m=='nop' or m=='int3': continue
        if m=='call' and op.startswith('0x'): C.append(int(op,16)); op='F'
        elif m[0]=='j': op=''
        elif 'rip' in op: op=re.sub(r'\[rip[^\]]*\]','[G]',op)
        op=R.sub(cls,op)
        op=re.sub(r'\[S[^\]]*\]','[S]',op)
        op=re.sub(r'xmm\d+','X',op)
        op=re.sub(r' \* [248]','*',op)
        op=re.sub(r'([+-]) (0x[0-9a-f]+|\d+)\]',r'+k]',op)
        T.append(m+' '+op)
    K=4
    sh=[hash_(tuple(T[i:i+K])) for i in range(max(1,len(T)-K+1))]
    return va,n,len(T),frozenset(sh),C
import zlib
def hash_(t): 
    b='|'.join(t).encode(); return zlib.crc32(b)|(zlib.adler32(b)&0xffff)<<32
if __name__=='__main__':
    F=[e for e in fs if 60<=e[1]<=6000]
    with Pool(4) as p: out=p.map(f,F,chunksize=400)
    pickle.dump(out,open('/home/claude/simidx.pkl','wb')); print(len(out))
