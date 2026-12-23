# nport.py DST SRC : port the solved source of SRC to DST: align the two functions, map addresses
import sys,os,re,difflib,collections
sys.path.insert(0,'/home/claude/s'); os.chdir('/home/claude/iblis-2r')
import vt,json
from capstone import *
dst,src=sys.argv[1].upper(),sys.argv[2].upper()
fs={int(e[0],16):e[1] for e in json.load(open('build/functions.json'))['functions']}
import simidx as I
def dec(va):
    md=Cs(CS_ARCH_X86,CS_MODE_64); o=vt.off(va); T=[];A=[]
    for i in md.disasm(vt.d[o:o+fs[va]],va):
        if i.mnemonic in('nop','int3'): continue
        op=i.op_str; t=None
        if i.mnemonic in('call','jmp') and op.startswith('0x'):
            t=int(op,16)
            if va<=t<va+fs[va]: t=None; op=''
            else: op='F'
        elif i.mnemonic[0]=='j': op=''
        m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',op)
        if m: t=i.address+i.size+(1 if m.group(1)=='+' else -1)*int(m.group(2),16); op=op.replace(m.group(0),'[G]')
        op=I.R.sub(I.cls,op); op=re.sub(r'xmm\d+','X',op); op=re.sub(r'\[S[^\]]*\]','[S]',op)
        T.append(i.mnemonic+' '+op); A.append(t)
    return T,A
Ts,As=dec(int(src,16)); Td,Ad=dec(int(dst,16))
m=collections.defaultdict(collections.Counter)
for tag,a,b,c,d in difflib.SequenceMatcher(None,Ts,Td,autojunk=False).get_opcodes():
    if tag=='equal' or (tag=='replace' and b-a==d-c):
        for i in range(b-a):
            if As[a+i] and Ad[c+i]: m[As[a+i]][Ad[c+i]]+=1
p=[q for q in ('queue/matched/%s/candidate.cpp'%src,'queue/submitted/%s/candidate.cpp'%src) if os.path.exists(q)][-1]
s=open(p).read()
mp={int(src,16):int(dst,16)}
for a,c in m.items():
    b=c.most_common(1)[0][0]
    if len(c)>1: print('ambiguous %X -> %s'%(a,{'%X'%k:v for k,v in c.items()}))
    if a!=b: mp[a]=b
import struct
def slot(va,k):
    o=vt.off(va+8*k)
    if o is None or o+8>len(vt.d): return None
    q=struct.unpack_from('<Q',vt.d,o)[0]-vt.rb+0x140000000
    return q if 0x140001000<=q<0x141600000 else None
S16=s.upper()
best=(0,{})
for a,b in list(mp.items()):
    if a<0x141600000: continue
    L={};n=0
    for k in range(40):
        x,y=slot(a,k),slot(b,k)
        if not x or not y or '%X'%x not in S16: break
        n+=1
        if x!=y and x not in mp: L[x]=y
    if n>best[0]: best=(n,L)
if best[0]>=2: mp.update(best[1])
mapped=set(mp.values())
def rep(mm):
    v=int(mm.group(2),16); 
    if v not in mp: return mm.group(0)
    n='%X'%mp[v]; h=mm.group(2)
    n=n.rjust(len(h),'0') if len(h)>9 else n
    return mm.group(1)+n
s2=re.sub(r'((?<![0-9A-Za-z])0x|_|(?<![0-9A-Fa-f]))((?:0000000)?14[0-9A-Fa-f]{7})(?![0-9A-Fa-f])',rep,s)
os.makedirs('work/'+dst,exist_ok=True); open('work/%s/candidate.cpp'%dst,'w').write(s2)
print('ported',src,'->',dst,'from',p,'; '.join('%X->%X'%x for x in mp.items() if x[0]!=int(src,16)))
miss=[ '%X'%x for x in set(a for a in Ad if a) if x not in set(As) and x not in mapped]
print('new addresses in DST not in source:',miss)
