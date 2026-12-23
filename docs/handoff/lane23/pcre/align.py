# monotone alignment of a file's functions (source order) with the image's functions
import sys,pickle,re
sys.path.insert(0,'/root/pcre'); import slice as S, cmp as C
from common import *
import glob,collections
def ours(o):
    obj=Obj(o); R={}
    for s in obj.functions():
        if s['name'].startswith('$'): continue
        sec=obj.sections[s['sec']-1]; d=sec['data'][s['value']:]; I=[C.norm(i) for i in C.md.disasm(d,0)]
        while I and I[-1] in('int3 ','nop '): I.pop()
        R[s['name']]=(len(d),I)
    return R
def go(f,lo,hi):
    O=ours('/root/pcre/out/8.41a/%s.obj'%f); src=[i.names[0] for i in S.items(S.R+'/%s.c'%f) if i.kind=='C' and i.body and S.is_func(i.clean)]
    src=list(dict.fromkeys(src)); V=[v for v in sorted(C.IM) if lo<=v<hi]
    def sc(n,v):
        if n not in O: return -.6
        a=O[n]; b=C.IM[v]
        if len(a[1])>5000: return 1-abs(a[0]-b[0])/max(a[0],b[0])
        A=collections.Counter(a[1]); B=C.IC[v]
        return 2*sum((A&B).values())/(len(a[1])+len(b[1]))-.25
    n,m=len(src),len(V); D=[[0]*(m+1) for _ in range(n+1)]; T=[[0]*(m+1) for _ in range(n+1)]
    for i in range(1,n+1):
        for j in range(1,m+1):
            c=[(D[i-1][j],1),(D[i][j-1]-.3,2),(D[i-1][j-1]+sc(src[i-1],V[j-1]),3)]
            D[i][j],T[i][j]=max(c)
    i,j=n,m; M=[]
    while i and j:
        t=T[i][j]
        if t==3: M.append((src[i-1],V[j-1],round(sc(src[i-1],V[j-1])+.25,3))); i-=1;j-=1
        elif t==1: i-=1
        else: M.append(('?',V[j-1],0)); j-=1
    return M[::-1],O
if __name__=='__main__':
    r={}
    for f,lo,hi in(('pcre_compile',0x1412CC3E0,0x1412D6900),('pcre_exec',0x1412D6900,0x1412E55A0),('pcre_study',0x1412E55A0,0x1412E6EC0),('pcre_xclass',0x1412E6EC0,0x1412E75C0),('pcre_newline',0x1412E75C0,0x1412E78C0),('pcre_valid_utf8',0x1412E78C0,0x1412E7CB0),('pcre_jit_compile',0x1412E7CB0,0x14130ABD0)):
        M,O=go(f,lo,hi)
        for n,v,s in M: print(f,'%X'%v,n,O[n][0] if n in O else '-',C.IM[v][0],s); r[n]=(v,f)
    pickle.dump(r,open('/root/pcre/map.pkl','wb'))
