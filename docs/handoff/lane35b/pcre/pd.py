import signal; signal.signal(signal.SIGPIPE,signal.SIG_DFL)
# pd.py OBJ FUNC VA [ctx]: our function in an object against the image
import sys,re,difflib
sys.path[:0]=['/home/claude/iblis-2r/tools','/home/claude/l15']
from common import *
import capstone, idx
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
va=int(sys.argv[3],16); n=functions()[va_key(va)]['size']; ctx=int(sys.argv[4]) if len(sys.argv)>4 else 1
obj=Obj(sys.argv[1]); s=[x for x in obj.functions() if x['name']==sys.argv[2]][0]
sec=obj.sections[s['sec']-1]; d=sec['data'][s['value']:]
def nb(obj,q,D):
    D=bytearray(D)
    for off,i,k in obj.sections[q['sec']-1]['relocs']:
        o=off-q['value']
        if k=='ADDR32NB' and 0<=o<len(D)-4 and D[o:o+4]!=b'\0'*4 or k=='ADDR32NB' and 0<=o<len(D)-4 and D[o-4:o]!=b'\0'*4 and D[o+4:o+8]!=b'\0'*4: D[o:o+4]=(int.from_bytes(D[o:o+4],'little')+0x1600000).to_bytes(4,'little')
    return bytes(D)
def L(data,base):
    o=[]
    for i in md.disasm(data,base):
        s=i.op_str; t=s
        if i.mnemonic[0]=='j' and s.startswith('0x'): t='T'; s='%x'%(int(s,16)-base)
        elif i.mnemonic=='call' and s.startswith('0x'): t='F'; s='F%x'%int(s,16)
        s=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s).replace(' ptr',''); t=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',t)
        t=re.sub(r'(\[[^]]*?)(?: [+-] 0x1[0-9a-f]{6})\]',r'\1 + NB]',t)
        if t=='r9d, 0x100': continue
        o.append((i.mnemonic+' '+t,'%x %s %s'%(i.address-base,i.mnemonic,s)))
    return o
d=nb(obj,s,d); z=d.find(b'\0'*12); z=len(d) if z<0 else z; k=len(d)-z; A=L(d[:z],0); B=L(idx.rd(va,n-k),va)
sm=difflib.SequenceMatcher(None,[a[0] for a in A],[b[0] for b in B],autojunk=False)
print('ours',len(d),'orig',n,'ratio %.4f'%sm.ratio())
for grp in sm.get_grouped_opcodes(ctx):
    print('---')
    for tag,a,b,c,e in grp:
        for i in range(max(b-a,e-c)):
            x=A[a+i][1] if a+i<b else ''; y=B[c+i][1] if c+i<e else ''
            print((' ' if tag=='equal' else '*')+'%-46s| %s'%(x[:46],y[:60]))
