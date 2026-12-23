import sys,os,re,difflib,shutil
R='/home/claude/iblis-2r'; sys.path[:0]=[R+'/tools',R+'/contrib/families/near']; os.chdir(R)
from common import *
import match,ltcg,pgo,homeslot,tlssched
from img import rd,md
SH=settings()['image']; IMG=Image(SH)
FN=functions()
match.functions=lambda: FN
import functools
for _n in ('known_symbols',):
    pass
DROPS={k:dict(dropped=sorted(v)) for k,v in ltcg.reviewed().items()}
def norm(i):
    s=i.op_str
    if i.mnemonic[0]=='j' : s=re.sub(r'^0x[0-9a-f]+$|^-?\d+$','T',s)
    elif i.mnemonic=='call': s=re.sub(r'^0x[0-9a-f]+$|^-?\d+$','X',s)
    s=re.sub(r'\[rip [+-] (0x[0-9a-f]+|\d+)\]|\[rip\]','[G]',s)
    return i.mnemonic+' '+s
def lst(d,base): return [(i.address-base,norm(i),i) for i in md.disasm(d,base)]
class Target:
    def __init__(s,va):
        s.va=int(va,16); s.k=va_key(va); s.size=FN[s.k]['size']; s.L=lst(rd(s.va,s.size),s.va); s.T=[x[1] for x in s.L]
        s.ref=[]
        for a,t,i in s.L:
            m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str)
            if m: s.ref.append(i.address+i.size+(1 if m[1]=='+' else -1)*int(m[2],16))
            elif (i.mnemonic=='call' or i.mnemonic=='jmp') and i.op_str.startswith('0x'):
                q=int(i.op_str,16); s.ref.append(q if not s.va<=q<s.va+s.size else None)
            else: s.ref.append(None)
def find(o,defs,va):
    t=[k for k,v in defs.items() if va_key(v)==va][0]; F=o.functions()
    if t.startswith('thunk:'): return None
    f=[x for x in F if undecorate_base(x['name'])==t] or [x for x in F if undecorate_base(x['name']).split('::')[-1]==t.split('::')[-1]]
    return f[0] if f else None
GROUP={}
for g in ('rax eax ax al ah','rbx ebx bx bl bh','rcx ecx cx cl ch','rdx edx dx dl dh','rsi esi si sil','rdi edi di dil','rbp ebp bp bpl')+tuple('r%d r%dd r%dw r%db'%(n,n,n,n) for n in range(8,16)):
    for x in g.split(): GROUP[x]='R'
def shape(t): return re.sub(r'\b[a-z][a-z0-9]+\b',lambda m:GROUP.get(m[0],m[0]),t)
def cost(T,L,refs):
    A=[x[1] for x in L]; B=T.T; c=0.0
    sm=difflib.SequenceMatcher(None,A,B,autojunk=False); mp={}
    for op,i,j,k,l in sm.get_opcodes():
        if op=='equal' or j-i==l-k:
            for x,y in zip(range(i,j),range(k,l)): mp[x]=y
    ia={x[0]:n for n,x in enumerate(L)}; ib={x[0]:n for n,x in enumerate(T.L)}
    for x,y in mp.items():
        p,q=L[x][2],T.L[y][2]
        if p.mnemonic[0]=='j' and q.mnemonic[0]=='j':
            try: u=ia.get(int(p.op_str,16)); w=ib.get(int(q.op_str,16)-T.va)
            except ValueError: continue
            if u is not None and mp.get(u)!=w and w is not None: c+=0.3
    for op,i,j,k,l in sm.get_opcodes():
        if op=='equal':
            for x,y in zip(range(i,j),range(k,l)):
                r=refs.get(L[x][0]); 
                if r and T.ref[y] and r!=T.ref[y]: c+=0.6
            continue
        n,m=j-i,l-k
        if n==m:
            for x,y in zip(range(i,j),range(k,l)):
                a,b=A[x],B[y]
                if shape(a)==shape(b): c+=0.45
                elif a.split()[0]==b.split()[0]: c+=0.7
                else: c+=1.0
        else:
            sa=[shape(t) for t in A[i:j]]; sb=[shape(t) for t in B[k:l]]
            mm=sum(b.size for b in difflib.SequenceMatcher(None,sa,sb,autojunk=False).get_matching_blocks())
            c+=0.45*mm+(max(n,m)-mm)+0.3*(min(n,m)-mm)
    return round(c,2)
def one(T,o,f,c):
    sec,a,b=o.extent(f); L=lst(sec['data'][a:b],0)
    rel={}
    for off,sym,t in sec['relocs']:
        if a<=off<b:
            q=o.symbols[sym]
            m=c.marker_for(q) if q['name'] and not q['name'].startswith(('$','__real','??_C')) else None
            if m: rel[off-a]=int(m,16) if isinstance(m,str) else m
    refs={}
    for x in L:
        i=x[2]
        for d in range(i.size):
            if x[0]+d in rel: refs[x[0]]=rel[x[0]+d]
    # drop int3 padding after end
    while L and L[-1][1].startswith(('int3','nop')) and len(L)>len(T.L): L.pop()
    return cost(T,L,refs)
def score(T,src,obj,defsrefs=None):
    """lowest cost over the matcher's normalisations"""
    defs,refs=defsrefs or markers(src)
    o=Obj(obj); f=find(o,defs,T.k)
    if not f: return 9999
    if not hasattr(T,'c'): T.c=match.Comparer(IMG,o,defs,refs)
    c=T.c; best=one(T,o,f,c)
    try:
        o2,recs=ltcg.strip(o,f,c.marker_for,DROPS)
        if o2 is not None: best=min(best,one(T,o2,o2.symbols[f['idx']],c))
    except Exception: pass
    if pgo.interesting(o,f):
        try:
            o2,n=pgo.normalise(o,f)
            if o2 is not None:
                best=min(best,one(T,o2,o2.symbols[f['idx']],c))
                if any('_tls_index' in z for z in n):
                    o3,n3=tlssched.normalise(o2,o2.symbols[f['idx']],IMG,T.va)
                    if o3 is not None: best=min(best,one(T,o3,o3.symbols[f['idx']],c))
        except Exception: pass
    if 0<best<8:
        try:
            o2,n=homeslot.normalise(o,f,IMG,T.va)
            if o2 is not None: best=min(best,one(T,o2,o2.symbols[f['idx']],c)+0.05)
        except Exception: pass
    return best
if __name__=='__main__':
    import time
    d='/root/s/pt/sc'; os.makedirs(d,exist_ok=True)
    for v in sys.argv[1:]:
        p=f'{d}/{v}.cpp'; shutil.copy(f'queue/attempted/{v}/best.cpp',p)
        r=compile_units([p]); T=Target('0x'+v); t=time.time(); print(v,score(T,p,r[p]) if r[p] else None,round(time.time()-t,3))
