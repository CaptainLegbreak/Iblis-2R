# my own check of the padding rule against the image: every loop head in verified functions (backward direct branch), decision derived from bytes only
import sys,os,json,collections,multiprocessing; sys.path.insert(0,'/tmp/lay/3/tools'); os.chdir('/tmp/lay/3')
from common import *
import ltcg,capstone
from capstone import x86
img=Image(settings()['image']); F=json.load(open('build/functions.json'))['functions']
M=set(int(x,16) for x in os.listdir('queue/matched') if x!='.gitkeep') if sys.argv[1]=='matched' else None
nop=lambda i:i.mnemonic=='nop' or (i.mnemonic=='xchg' and i.op_str in('ax, ax','eax, eax'))
def one(r):
    f,n=int(r[0],16),r[1]; C=collections.Counter(); ex=[]
    I=list(ltcg._md().disasm(img.read(f-0x140000000,n),f)); at={i.address:k for k,i in enumerate(I)}; heads=set()
    for i in I:
        if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type==x86.X86_OP_IMM and f<i.operands[0].imm<=i.address: heads.add(i.operands[0].imm)
    for h in heads:
        k=at.get(h)
        if k is None: C['off']+=1; continue
        j=k
        while j and nop(I[j-1]): j-=1
        here=I[j].address; got=h-here; L=ltcg._lead(I[k:k+16]); want=ltcg._pad_bytes(here,16,L); full=-here%16
        if got and h%16: C['nops, head not at 16']+=1; continue
        if not full: C['already at 16']+=1; continue
        C[('padded' if got else 'not padded','rule '+('pads' if want else 'leaves'))]+=1
        if (got>0)!=(want>0): ex.append((bool(got),'%X'%f,'%X'%h,full,L,' '.join('%s%d'%(x.mnemonic,x.size) for x in I[k:k+6])))
    return C,ex
if __name__=='__main__':
    T=collections.Counter(); E=[]
    todo=[r for r in F if M is None or int(r[0],16) in M]
    with multiprocessing.get_context('fork').Pool(4) as p:
        for c,e in p.imap_unordered(one,todo,chunksize=100): T+=c; E+=e
    print(len(todo),dict(T)); print('padded where the rule leaves:',sum(e[0] for e in E)); 
    for e in [e for e in E if e[0]][:12]: print(' ',e[1:])
    N=[e for e in E if not e[0]]; print('bare where the rule pads:',len(N)); print(collections.Counter(e[3] for e in N).most_common(16)); 
    for e in N[:10]: print(' ',e[1:])
