"""protosweep.py lo hi out : gives each solved callee's declaration the scalar parameter and return types of its verified definition, and scores every open near miss"""
import sys,os,json,glob,re
A=sys.argv[:]; os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'contrib'); sys.path.insert(0,'tools'); sys.argv=['x','140000000']
import callees as C, multiprocessing as mp; from common import *
SC=re.compile(r'^(?:const\s+)?((?:unsigned |signed )?(?:char|short|int|long long|long|__int64)|unsigned|bool|float|double|wchar_t|(?:u?int(?:8|16|32|64)_t)|BYTE|WORD|DWORD|BOOL|size_t)\b\s*(\w*)$')
MP={'uint8_t':'unsigned char','int8_t':'signed char','uint16_t':'unsigned short','int16_t':'short','uint32_t':'unsigned int','int32_t':'int','uint64_t':'unsigned long long','int64_t':'long long','unsigned':'unsigned int','BYTE':'unsigned char','WORD':'unsigned short','DWORD':'unsigned int','BOOL':'int','size_t':'unsigned long long','__int64':'long long','unsigned __int64':'unsigned long long','signed int':'int'}
def ty(x): return MP.get(x.strip(),x.strip())
def norm(t): return re.sub(r'\s+',' ',t).strip()
def defsig(v,memo={}):
    if v not in memo:
        s=C.src(v); m=C.DEF(v).search(s) if s else None
        memo[v]=None
        if m:
            ret=re.sub(r'\b(static|inline|__forceinline|extern "C"|__declspec\(\w+\)|__fastcall|__cdecl)\b','',m.group(2)).strip()
            memo[v]=(norm(ret),[norm(p) for p in C.split(m.group(4))],'::' in m.group(3))
    return memo[v]
DR=re.compile(r'^([ \t]*(?:extern "C"\s+|static\s+)*)([^\n;(){}]*?[\s\*&])(~?\w+)\(([^;\n{}]*)\)([^;\n]*;[ \t]*//\s*0x0*([0-9A-Fa-f]{8,9})\b[^\n]*)$',re.M)
def conv(s):
    ch=[]
    def r(m):
        v=m[6].upper(); d=defsig(v)
        if not d: return m[0]
        ps=C.split(m[4]); 
        if len(ps)!=len(d[1]): 
            if len(ps)<len(d[1]): pass
            return m[0]
        out=[]; c=False
        for a,b in zip(ps,d[1]):
            a=a.strip(); x=SC.match(re.sub(r'\s*=.*','',a)); y=SC.match(b)
            if x and y and ty(x[1])!=ty(y[1]): out.append((ty(y[1])+' '+x[2]).strip()); c=True
            else: out.append(a)
        ret=m[2]; x=SC.match(norm(ret)); y=SC.match(d[0])
        if x and y and ty(x[1])!=ty(y[1]): ret=ty(y[1])+' '; c=True
        if c: ch.append(v)
        return f'{m[1]}{ret}{m[3]}({", ".join(out)}){m[5]}' if c else m[0]
    t=DR.sub(r,s); return t,ch
def one(v):
    try:
        s=open(f'queue/attempted/{v}/best.cpp').read(); t,ch=conv(s); k=[c for c in ch if ':' not in c]
        if not k: return (v,None,None,ch) if ch else None
        return v,C.judge(v,s,'b')[:2],C.judge(v,t,'t')[:2],ch
    except Exception as e: return v,('ERR',repr(e)[:80]),None,[]
if __name__=='__main__':
    lo,hi=int(A[1]),int(A[2]); F=functions(); L=[]; seen=set()
    for r in sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1])):
        v,sz,D,c=r
        if not lo<=c<=hi or v in seen: continue
        seen.add(v)
        if (F.get('0x'+v.zfill(16)) or {}).get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json') or not os.path.exists(f'queue/attempted/{v}/best.cpp'): continue
        L.append(v)
    DONE=set()
    if os.path.exists(A[3]):
        for l in open(A[3]):
            try: DONE.add(json.loads(l)[0])
            except Exception: pass
    L=[v for v in L if v not in DONE]
    print(len(L),flush=True); o=open(A[3],'a')
    with mp.Pool(2) as p:
        for r in p.imap_unordered(one,L):
            if r: o.write(json.dumps(r)+'\n'); o.flush()
    o.write('"END"\n')
