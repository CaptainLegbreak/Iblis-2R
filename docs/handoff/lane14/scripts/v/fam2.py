import sys,re
A=sys.argv[1:]; sys.argv=['x']
sys.path.insert(0,'/home/claude/v'); import famgen as G
import difflib
def L(va):
    s=G.img[G.off(va):G.off(va)+G.F[va]]; o=[]
    for i in G.md.disasm(s,va):
        t=i.op_str
        if 'rip' in t: t=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]','[rip]',t)
        if i.mnemonic[0]=='j' or i.mnemonic=='call': t='X' if t.startswith('0x') else t
        o.append(i.mnemonic+' '+t)
    return o
b=L(int(A[0],16))
for v in A[1:]:
    c=L(int(v,16)); d=[x for x in difflib.unified_diff(b,c,lineterm='',n=0) if not x.startswith(('---','+++','@@'))]
    print(v,len(b),len(c),len(d),d[:14])
