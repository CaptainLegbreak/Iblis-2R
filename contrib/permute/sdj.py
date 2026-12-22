# a smooth judge for automut: 0 when EQUAL, else 10 per instruction that is missing or extra + 1 per instruction whose registers or numbers differ
# (after pgo.normalise). install(automut) puts it in place of automut.judge.
import sys,os,re,json,difflib,struct
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.dirname(os.path.dirname(H))
sys.path[:0]=[R+'/contrib',R+'/tools']
import pgo,capstone
from common import Obj,settings,markers,va_key,undecorate_base
_md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); _o={}
_LEN=None
def orig(va):
    global _LEN
    if va in _o: return _o[va]
    if _LEN is None: _LEN={int(r[0],16):r[1] for r in json.load(open(R+'/build/functions.json'))['functions']}
    d=open(settings()['image'],'rb'); h=d.read(0x1000); pe=struct.unpack_from('<I',h,0x3c)[0]; n=struct.unpack_from('<H',h,pe+6)[0]; opt=struct.unpack_from('<H',h,pe+20)[0]
    rva=va-0x140000000
    for i in range(n):
        vs,a,rs,rp=struct.unpack_from('<IIII',h,pe+24+opt+40*i+8)
        if a<=rva<a+vs: off=rp+rva-a
    d.seek(off); b=d.read(_LEN[va]); _o[va]=[(i.mnemonic,i.op_str) for i in _md.disasm(b,0)]
    return _o[va]
def ours(va,f):
    o=Obj(f[:-4]+'.obj'); defs,_=markers(f); k=va_key('0x%016X'%va)
    t=[a for a,v in defs.items() if va_key(v)==k][0]
    F=[s for s in o.functions() if undecorate_base(s['name'])==t] or [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1]==t.split('::')[-1]]
    s=F[0]
    if pgo.interesting(o,s):
        o2,_=pgo.normalise(o,s); o=o2; s=o.symbols[s['idx']]
    sec,a,b=o.extent(s); L=[(i.mnemonic,i.op_str) for i in _md.disasm(sec['data'][a:b],0)]
    while L and L[-1][0] in ('int3','nop'): L.pop()
    return L
def n(x):
    m,p=x
    if m=='nop': return 'nop'
    if m[0]=='j' and p.startswith('0x') or m=='call' and p.startswith('0x'): return m
    return m+' '+re.sub(r'\[rip[^\]]*\]','[rip]',p)
RX=re.compile(r'\b(r\d+[dwb]?|[re]?[abcd]x|[re]?[sd]il?|[re]?[bs]pl?|[abcd][lh]|xmm\d+)\b')
def cl(s): return re.sub(r'0x[0-9a-f]+|\b\d+\b','N',RX.sub('R',s)) if s!='nop' else s
def score(va,f):
    a=[n(x) for x in ours(va,f)]; b=[n(x) for x in orig(va)]
    a=[x for x in a if x!='nop']; b=[x for x in b if x!='nop']
    t=0
    for op,i,j,k,l in difflib.SequenceMatcher(None,[cl(x) for x in a],[cl(x) for x in b],autojunk=False).get_opcodes():
        if op=='equal': t+=sum(1 for x,y in zip(a[i:j],b[k:l]) if x!=y)
        else: t+=10*max(j-i,l-k)
    return t
def install(automut):
    base=automut.judge
    def judge(va,f):
        st,d,p=base(va,f)
        if d==0 or st=='EXC' : return st,d,p
        try: s=score(int(va,16),f)
        except Exception as e: return st,99999,'score '+repr(e)[:80]
        return st,max(s,1),'(%s) %s'%(d,p)
    automut.judge=judge
