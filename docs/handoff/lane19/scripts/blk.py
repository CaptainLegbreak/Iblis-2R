# blk.py VA [min]: compiles /home/claude/new/VA.cpp and lists the blocks of instructions that only one side has (registers and offsets ignored)
import sys,re,struct,difflib,subprocess; sys.path.insert(0,'/home/claude/iblis-2r/tools'); sys.path.insert(0,'/home/claude/s'); import common
from q import D,off
import capstone,json
va=int(sys.argv[1],16); mn=int(sys.argv[2]) if len(sys.argv)>2 else 3
F={int(a,16):n for a,n,*_ in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']}
src=sys.argv[3] if len(sys.argv)>3 else '/home/claude/new/%X.cpp'%va
ob='/tmp/ob/blk_%X.obj'%va; print(common.compile_unit(src,ob)[0])
b=open(ob,'rb').read()
nsec,_,sp,ns=struct.unpack_from('<HIII',b,2); strt=sp+18*ns
def nm(i):
    r=b[sp+18*i:sp+18*i+8]
    if r[:4]==b'\0\0\0\0':
        k=strt+struct.unpack('<I',r[4:])[0]; return b[k:b.index(b'\0',k)].decode()
    return r.rstrip(b'\0').decode()
i=0;C=b''
while i<ns:
    v,sec,ty,cl,na=struct.unpack_from('<IhHBB',b,sp+18*i+8)
    if ty==0x20 and sec>0 and '%X'%va in nm(i):
        h=20+40*(sec-1); sz,ro=struct.unpack_from('<II',b,h+16); C=b[ro+v:ro+sz]
    i+=1+na
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
L=[(i.address,(i.mnemonic+' '+i.op_str).replace(' ptr','').strip()) for i in md.disasm(C,0)]
G=[(i.address-va,(i.mnemonic+' '+i.op_str).replace(' ptr','').strip()) for i in md.disasm(D[off(va):off(va)+F[va]],va)]
def nz(s):
    s=s.lower().replace(' ptr',''); m=s.split(' ')[0]
    im=re.findall(r'(?<![\w])0x[0-9a-f]+|(?<![\w\[+])\b\d+\b',s) if m not in('call',) and m[0]!='j' else []
    return m+' '+','.join(re.sub('^0x','',x) for x in im[-1:]) if m in('cmp','add','mov','lea','imul','and','sub') else m
a=[nz(s) for _,s in L]; b=[nz(s) for _,s in G]
for t,i,j,k,l in difflib.SequenceMatcher(None,a,b,False).get_opcodes():
    if t!='equal' and max(j-i,l-k)>=mn:
        print('--',t,'ours %X..%X (%d)'%(L[min(i,len(L)-1)][0],L[min(j,len(L)-1)][0],j-i),'image %X..%X (%d)'%(G[min(k,len(G)-1)][0],G[min(l,len(G)-1)][0],l-k))
        for x in L[i:j][:14]: print('    o %X %s'%x)
        for x in G[k:l][:14]: print('    i %X %s'%x)
