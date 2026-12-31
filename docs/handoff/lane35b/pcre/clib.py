# clib.py: compile a variant and score it (ratio, size) without match.py's checks
import sys,os,re,difflib,subprocess; sys.path[:0]=['/root/pcre','/home/claude/iblis-2r/tools','/home/claude/l15']
os.environ.pop('TMPDIR',None)
from common import *
import capstone, idx, gen as G
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); _O={}
def L(data,base):
    o=[]
    for i in md.disasm(data,base):
        t=i.op_str
        if i.mnemonic[0]=='j' and t.startswith('0x'): t='T'
        elif i.mnemonic=='call' and t.startswith('0x'): t='F'
        t=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',t); t=re.sub(r'(\[[^]]*?)(?: [+-] 0x1[0-9a-f]{6})\]',r'\1 + NB]',t)
        if t in('r9d, 0x100','r9d, 0x7ffffffe','r9d, 0x40000','r9, 0xffffffffffffff00') and i.mnemonic=='mov': continue
        o.append(i.mnemonic+' '+t)
    return o
def mk(x):
    p=x.split()[0]
    x=re.sub(r'(q|d)word ','',x)
    if p[0]=='j' or p=='call': return p
    x=re.sub(r'\[r[sb]p( [+-] \w+)?\]','[S]',x)
    return re.sub(r'\b(r[a-ds][xip]|r[bs]p|r\d+[dwb]?|e[a-ds][xip]|ebp|[a-d][lhx]|[sd]il?|bpl|spl)\b','R',x)
def nb(obj,q,D):
    D=bytearray(D)
    for off,i,k in obj.sections[q['sec']-1]['relocs']:
        o=off-q['value']
        if k=='ADDR32NB' and 0<=o<len(D)-4 and D[o:o+4]!=b'\0'*4 or k=='ADDR32NB' and 0<=o<len(D)-4 and D[o-4:o]!=b'\0'*4 and D[o+4:o+8]!=b'\0'*4: D[o:o+4]=(int.from_bytes(D[o:o+4],'little')+0x1600000).to_bytes(4,'little')
    return bytes(D)
def orig(va):
    if va not in _O: n=functions()[va_key(va)]['size']; _O[va]=(n,L(idx.rd(va,n),va))
    return _O[va]
def score(name,t,tag):
    va=G.FN[name]; os.makedirs('/tmp/cl',exist_ok=True); s='/tmp/cl/%X.%s.cpp'%(va,re.sub(r'\W','_',tag)); open(s,'w').write(t)
    r=compile_unit(s,s[:-4]+'.obj')
    if not r[0]: return 0,0,[l for l in str(r[1]).splitlines() if 'error' in l][:1]
    d,_=markers(s); f=[a for a,v in d.items() if v==va][0]
    obj=Obj(s[:-4]+'.obj'); q=[x for x in obj.functions() if x['name']==f]
    if not q: return 0,0,'gone'
    q=q[0]; n,B=orig(va); D=obj.sections[q['sec']-1]['data'][q['value']:]; D=nb(obj,q,D); z=D.find(b'\0'*12); z=len(D) if z<0 else z; k=len(D)-z; A=L(D[:z],0); B=L(idx.rd(va,n-k),va) if k else B
    r=difflib.SequenceMatcher(None,A,B,autojunk=False).ratio()
    if os.environ.get('MASK'): r=difflib.SequenceMatcher(None,[mk(x) for x in A],[mk(x) for x in B],autojunk=False).ratio()+r/1000
    if os.environ.get('PAT') and bytes.fromhex(os.environ['PAT']) in bytes(D): r+=.02
    return round(r,6),len(D)-n,''
