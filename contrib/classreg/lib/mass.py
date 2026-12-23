# many variants of one function in one unit: score(va,[src,...]) -> [(lines off, ours)]
import sys,os,re,struct,json,difflib,itertools
R=__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+''; cwd=os.getcwd(); os.makedirs(R+'/work/_cc',exist_ok=True); os.chdir(R); sys.path[:0]=['tools']
import common,capstone
from concurrent.futures import ThreadPoolExecutor
MD=lambda: capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def norm(code):
    out=[]
    for i in MD().disasm(code,0):
        s=i.op_str
        if i.mnemonic[0]=='j' and s.startswith('0x'): s='L'
        elif i.mnemonic=='call' and s.startswith('0x'): s='F'
        out.append(i.mnemonic+' '+re.sub(r'\[rip( [+-] 0x[0-9a-f]+)?\]','[G]',s))
    return out
_d=open(common.settings()['image'],'rb').read(); _f=json.load(open('build/functions.json')); _f=_f['functions'] if isinstance(_f,dict) else _f; SZ={int(e[0],16):e[1] for e in _f}
def orig(va):
    d=_d; pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; op=struct.unpack_from('<H',d,pe+20)[0]; rva=va-0x140000000
    for i in range(ns):
        vs,a,rs,rp=struct.unpack_from('<IIII',d,pe+24+op+40*i+8)
        if a<=rva<a+vs: off=rp+rva-a
    return norm(d[off:off+SZ[va]])
def unit(srcs):
    top='#include <emmintrin.h>\n#include <intrin.h>\ninline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }\n'
    b=''
    if any('(unsigned long long nSize, int)' in s for _,s in srcs):
        top+='''typedef void* (*GAl)(unsigned long long, unsigned long long, int);
extern GAl gAl; void* gAlD(unsigned long long, unsigned long long, int);
inline void* GAlloc(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0) { return gAl ? gAl(nSize, nAlignment, nFlags) : gAlD(nSize, nAlignment, nFlags); }
inline void* operator new(unsigned long long nSize, int) noexcept { return GAlloc(nSize, 8); }
'''
    for k,s in srcs:
        s=re.sub(r'inline void\* operator new\(unsigned long long nSize, int\).*\n','',s)
        s=re.sub(r'#include.*\n','',s); s=re.sub(r'inline void\* operator new\(unsigned long long, void.*\n','',s)
        b+='namespace v%dq {\n%s\n}\n'%(k,s)
    return top+b
CNT=itertools.count()
def objs(src,extra=()):
    n=__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/work/_cc/m%d_%d'%(os.getpid(),next(CNT)); open(n+'.cpp','w').write(src)
    ok,out=common.compile_unit(n+'.cpp',n+'.obj',list(extra))
    if not ok: raise SystemExit(out[-1500:])
    b=open(n+'.obj','rb').read(); os.remove(n+'.obj'); os.remove(n+'.cpp')
    if b[:4]==b'\0\0\xff\xff': raise SystemExit('bigobj')
    n=struct.unpack_from('<H',b,2)[0]; sp,ns=struct.unpack_from('<II',b,8); st=sp+18*ns; i=0
    while i<ns:
        e=b[sp+18*i:sp+18*i+18]; nm=e[:8]
        nm=nm.rstrip(b'\0').decode() if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0')[0].decode()
        v,s,t,c,a=struct.unpack('<IhHBB',e[8:]); i+=1+a
        if s>0 and t==0x20:
            h=20+struct.unpack_from('<H',b,16)[0]+40*(s-1); sz,ptr=struct.unpack_from('<II',b,h+16); yield nm,b[ptr+v:ptr+sz]
def code(va,srcs,per=60,extra=()):
    J=list(enumerate(srcs)); G=[J[i:i+per] for i in range(0,len(J),per)]; out={}
    def o(g): return {int(m.group(1)):norm(c) for nm,c in objs(unit(g),extra) for m in [re.match(r'\?sub_%016X@v(\d+)q@@'%va,nm)] if m}
    with ThreadPoolExecutor(4) as ex:
        for r in ex.map(o,G): out.update(r)
    return [out[k] for k,_ in J]
def diff(a,b): return sum((i2-i1)+(j2-j1) for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes() if t!='equal')
def score(va,srcs,**k):
    O=orig(va); C=code(va,srcs,**k); return [diff(O,c) for c in C]
def head(c,n=24):
    k=next(i for i,x in enumerate(c) if '+ 8], 0x8' in x or '+ 8], 7' in x or '+ 8], 0x13' in x); return c
def sdiff(a,b,ctx=1):
    r=[]
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if t!='equal': r+=['  . '+x for x in a[max(0,i1-ctx):i1]]+['  - '+x for x in a[i1:i2]]+['  + '+x for x in b[j1:j2]]
    return '\n'.join(r)
