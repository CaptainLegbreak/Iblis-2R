import sys,os,re,struct,json,difflib,collections
R=os.environ.get('IBLIS_2R','/home/claude/iblis-2r'); sys.path.insert(0,R+'/tools')
import common, match
from common import *
import capstone
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); MD.detail=False
IMG=Image(settings()['image'])
FN=functions(); STARTS={int(k,16) for k in FN}
def decode(b,va,rel=None):
    """[(text, offset, size, (symbol or address, ) )]"""
    out=[];end=va+len(b);o=0
    pos=0
    for i in MD.disasm(b,va):
        pos=i.address-va+i.size
        t=i.op_str;m=i.mnemonic;ref=None
        r=None
        if rel is not None:
            for k in range(i.address-va,i.address-va+i.size):
                if k in rel: r=rel[k]; break
        if r is not None:
            ref=r
            t=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[REL]',t)
            if m=='call' or m[0]=='j': t='[REL]' if '[' in t else 'REL'
            elif '[REL]' not in t and r[2]=='ADDR32NB' and '[' in t:
                t=re.sub(r'( \+ 0x[0-9a-f]+)?\]',' + IMG]',t)
            elif '[REL]' not in t:
                t=re.sub(r'0x[0-9a-f]+(?=\]?$)|(?<![\w])\d+$','ABS',t)
        elif m=='call' or m[0]=='j':
            if t.startswith('0x'):
                a=int(t,16)
                if va<=a<end: t='J'
                else: ref=a; t='REL'
            elif '[rip' in t:
                q=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',t); ref=i.address+i.size+(int(q[2],16) if q[1]=='+' else -int(q[2],16)); t='[REL]'
        elif '[rip' in t:
            q=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',t)
            ref=i.address+i.size+(int(q[2],16) if q[1]=='+' else -int(q[2],16)) if q else i.address+i.size
            t=re.sub(r'\[rip[^\]]*\]','[REL]',t)
            if m=='call' or m[0]=='j': t='[REL]'
        if r is None and ref is None and '[' in t and 'rip' not in t:
            q=re.search(r' \+ (0x[0-9a-f]{6,7})\]',t)
            if q and int(q[1],16)>=0x100000: ref=BASE+int(q[1],16); t=t.replace(q[0],' + IMG]')
        out.append((m+' '+t,i.address-va,i.size,ref))
    return out
def orig(va): 
    n=FN[va_key(va)]['size']; return IMG.read(int(va,16)-BASE,n)
_O={}
def odec(va):
    if va not in _O: _O[va]=decode(orig(va),int(va,16))
    return _O[va]
def target(obj,src,va):
    defs,refs=markers(src)
    t=[k for k,v in defs.items() if va_key(v)==va_key(va)]
    if not t: return None
    t=t[0]; fs=obj.functions()
    ts=[s for s in fs if undecorate_base(s['name'])==t] or [s for s in fs if undecorate_base(s['name']).split('::')[-1]==t.split('::')[-1]]
    return ts[0] if ts else None
def ours(obj,sym):
    sec=obj.sections[sym['sec']-1]
    later=[s['value'] for s in obj.symbols.values() if s['sec']==sym['sec'] and s['type']==0x20 and s['value']>sym['value'] and not is_funclet_label(s['name'])]
    end=min(later) if later else len(sec['data'])
    rel={}
    for off,idx,kind in sec['relocs']:
        if sym['value']<=off<end:
            a=struct.unpack('<i',sec['data'][off:off+4])[0]
            rel[off-sym['value']]=(obj.symbols[idx]['name'],a,kind)
    return sec['data'][sym['value']:end],rel
def loose(objpath,src,va):
    """dict: size, osize, ratio, bind {(symbol name)-> Counter(addresses)}, ours calls unmatched, orig calls unmatched"""
    obj=Obj(objpath); sym=target(obj,src,va)
    if not sym: return None
    b,rel=ours(obj,sym)
    a=decode(b,0x10000000,rel); o=odec(va)
    sm=difflib.SequenceMatcher(None,[x[0] for x in a],[x[0] for x in o],autojunk=False)
    bind=collections.defaultdict(collections.Counter); ua=[];uo=[]
    mt=0
    for tag,i1,i2,j1,j2 in sm.get_opcodes():
        if tag=='equal':
            mt+=i2-i1
            for x,y in zip(a[i1:i2],o[j1:j2]):
                if isinstance(x[3],tuple) and isinstance(y[3],int):
                    n,ad,k=x[3]; 
                    extra=int(k[-1]) if k.startswith('REL32') and k!='REL32' else 0
                    bind[n][y[3]-ad if k.startswith('REL32') else y[3]]+=min(9,i2-i1)
        else:
            ua+=[x[3][0] for x in a[i1:i2] if x[0].startswith('call') and isinstance(x[3],tuple)]
            uo+=[y[3] for y in o[j1:j2] if y[0].startswith('call') and isinstance(y[3],int)]
    return dict(size=len(b),osize=len(orig(va)),ratio=2*mt/(len(a)+len(o)),n=len(o),bind=bind,ua=ua,uo=uo,sym=sym['name'])

import ltcg
_DR=None
_AR=({'rcx','ecx','cx','cl','xmm0'},{'rdx','edx','dx','dl','xmm1'},{'r8','r8d','r8w','r8b','xmm2'},{'r9','r9d','r9w','r9b','xmm3'})
_AN=None
def symaddr(n):
    """release address a symbol of ours stands for, by its name"""
    global _AN
    if _AN is None:
        import csv
        _AN={r['name'].split('::')[-1]:int(r['address'],16) for r in csv.DictReader(open(R+'/names.csv',errors='replace')) if r['name']}
    u=undecorate_base(n).split('::')[-1]; m=re.match(r'(?:Call_)?sub_0*([0-9A-F]{9})$',u)
    return int(m[1],16) if m else _AN.get(u)
def stripdrop(a):
    """our instructions without the setups of arguments the reviewed table says are dropped (what match.py removes)"""
    global _DR
    if _DR is None: _DR=ltcg.table(True)
    out=set()
    for i,x in enumerate(a):
        if not((x[0]=='call REL' or x[0]=='jmp REL') and isinstance(x[3],tuple)): continue
        e=_DR.get(symaddr(x[3][0]))
        if not e: continue
        for p in e['dropped']:
            if p>3: continue
            for j in range(i-1,max(-1,i-25),-1):
                t=a[j][0]; mn,_,op=t.partition(' ')
                if mn in('call','ret','jmp'): break
                d=op.split(',')[0].strip()
                if d in _AR[p]:
                    if mn in('mov','xor','lea','movzx','movsx','movsxd','movabs','or'): out.add(j)
                    break
                if any(re.search(r'\b'+r+r'\b',op) for r in _AR[p]): break
    return [x for j,x in enumerate(a) if j not in out] if out else None
def addcands(A):
    """(callee, argument) of every difference, when all there is are argument setups the image lacks"""
    a=stripdrop(A[0]) or A[0]; o=A[1]; res=[]
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,[x[0] for x in a],[x[0] for x in o],autojunk=False).get_opcodes():
        if t=='equal': continue
        if t!='delete': return None
        for i in range(i1,i2):
            mn,_,op=a[i][0].partition(' '); d=op.split(',')[0].strip(); p=[k for k in range(4) if d in _AR[k]]
            if mn not in('mov','xor','lea','movzx','movsx','movsxd','movabs','or') or not p: return None
            for k in range(i+1,min(len(a),i+25)):
                if a[k][0] in('call REL','jmp REL') and isinstance(a[k][3],tuple):
                    q=symaddr(a[k][3][0]); res.append(('%09X'%q if q else a[k][3][0],p[0])); break
            else: return None
    return res
