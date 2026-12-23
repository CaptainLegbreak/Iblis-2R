import json,sys,bisect
sys.path.insert(0,'/root/sweep'); import xref as X, capstone
r=json.load(open('/root/sweep/newfn.json')); g=[x for x in r if x[4]=='game']; md=capstone.Cs(3,8) if 0 else capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
D=X.D;B=X.B; A=[l[0] for l in X.L]; ns=sorted(A+[x[0] for x in r]); rd=lambda a,n:D[X.off(a-B):X.off(a-B)+n]
def txt(a,n): return ' ; '.join(m+' '+o for _,_,m,o in md.disasm_lite(rd(a,n),a))
bad=0
for x in g:
    a,n=x[0],x[1]; nx=ns[bisect.bisect_right(ns,a)]; tail=rd(a+n,nx-a-n); t=tail.strip(b'\xcc')
    ok=not t
    if not ok: bad+=1; print('AFTER %X+%d next %X: %d bytes left, %s'%(a,n,nx,len(t),txt(a+n,min(len(tail),40))[:160]))
print('with something behind',bad)
for x in g:
    if x[2]!='ret': print('END %X %d %s : %s'%(x[0],x[1],x[2],txt(x[0],x[1])[-160:]))
for x in g:
    if not 0x140EAF200<=x[0]<0x140ED1D00: print('%X %d %s | %s'%(x[0],x[1],x[5][0],txt(x[0],x[1])[:110]))
