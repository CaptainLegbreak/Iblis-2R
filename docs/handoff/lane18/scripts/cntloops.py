import sys; sys.path.insert(0,'tools'); sys.path.insert(0,'/home/claude/scripts')
import capstone, common
base=0x140000000
pe=common.Image('/home/claude/image/d2r95032.pe')
F=common.functions(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
ks=sorted(F, key=lambda k:int(k,16) if isinstance(k,str) else k)
for k in ks:
    a=int(k,16) if isinstance(k,str) else k
    if not lo<=a<hi: continue
    sz=F[k].get('size') or F[k].get('n') or 0
    d=pe.read(a-base,sz); L=list(md.disasm(d,a)); out=[]
    for i,x in enumerate(L):
        if x.mnemonic=='sub' and x.op_str.endswith(', 1') and i+1<len(L) and L[i+1].mnemonic=='jne':
            t=int(L[i+1].op_str,16); r=x.op_str.split(',')[0]
            nb=sum(1 for y in L if t<=y.address<=x.address)
            out.append('%s:%d'%(r,nb))
    print('%X %d %s %s'%(a,sz,F[k].get('state'),' '.join(out))) if out else None
