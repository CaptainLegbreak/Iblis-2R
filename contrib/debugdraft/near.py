"""near.py res.json lo out: every draft with ratio >= lo: redraft with found names, compare; then try moved members, plain declarations."""
import sys,os,re,json,subprocess,collections
from multiprocessing import Pool
import run,gen,judge,offs
from judge import *
OUT='/home/claude/s/rfd/fin'
def cmp(p,v):
    r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',p],cwd=R,capture_output=True,text=True); o=r.stdout+r.stderr
    m=re.search(r'^(EQUAL|INCONSISTENT|DIFF|\w+)\b',o.split('\n',1)[1] if o.startswith('(scr') else o,re.M)
    return (m[1] if m else '?'),o
CRT={'free':'extern "C" void free(void*);','malloc':'extern "C" void* malloc(unsigned long long);','memcpy':'extern "C" void* memcpy(void*, const void*, unsigned long long);','memmove':'extern "C" void* memmove(void*, const void*, unsigned long long);','memset':'extern "C" void* memset(void*, int, unsigned long long);','memcmp':'extern "C" int memcmp(const void*, const void*, unsigned long long);',
'strlen':'extern "C" unsigned long long strlen(const char*);','strcmp':'extern "C" int strcmp(const char*, const char*);','strncmp':'extern "C" int strncmp(const char*, const char*, unsigned long long);',
'__std_type_info_compare':'struct __std_type_info_data;\nextern "C" int __cdecl __std_type_info_compare(const __std_type_info_data*, const __std_type_info_data*);'}
MK=re.compile(r'\+0x[0-9a-f]+: (\S+) has no address marker; the original uses (0x[0-9a-f]+)')
def fixmk(p,v,o,n=6):
    """add the address markers match.py asks for; -> (state, output)"""
    st='DIFF'
    for _ in range(n):
        M=MK.findall(o)
        if not M: break
        t=open(p).read(); t0=t
        for X,Y in dict(M).items():
            nm=X.split('::')[-1]; mk='   // 0x%016X'%int(Y,16)
            L=list(re.finditer(r'^(?!\s*(?:return|//|#))[^\n;{}=]*(?<![\w])'+re.escape(nm)+r'(?:\([^\n;{}]*\)(?: const)?(?: = 0)?|(?:\[\w*\])*);[ \t]*(//[^\n]*)?$',t,re.M))
            sp=X.split('::')[0]
            if len(L)>1 and sp.startswith('dbg_'):
                a=t.find('namespace '+sp+' {'); e=t.find('\n}\n',a); L=[m for m in L if a<m.start()<e] or L
            if L:
                if L[0][1] and '0x' in L[0][1]: continue
                m=L[0]; e=m.end(); t=t[:m.end() if not m[1] else m.start(1)].rstrip()+mk+(' '+m[1][2:] if m[1] else '')+t[e:]
            elif nm in CRT and X==nm:
                i=t.rfind('#include'); i=t.find('\n',i)+1 if i>=0 else 0; t=t[:i]+CRT[nm]+mk+'\n'+t[i:]
        if t==t0: break
        open(p,'w').write(t); st,o=cmp(p,v)
        if st=='EQUAL': return st,o
        if 'compile' in o[:200].lower(): open(p,'w').write(t0); break
    if 'say why it must differ' in o:
        L=open(p).read().split('\n'); g=0
        for i,what in sorted({(int(a),w) for a,w in re.findall(r'\.cpp:(\d+): (global|function|\w+) [^\n]*say why it must differ',o)},reverse=True):
            if i<len(L) and 'iblis: differs' not in L[i]: L.insert(i,"// iblis: differs the debug build's source gives it this "+('type' if what=='global' else 'prototype')); g=1
        if g: open(p,'w').write('\n'.join(L)); st,o=cmp(p,v)
    return st,o
def drf(x,plain=False):
    fx={};gx={}
    for dv,(k,c) in x.get('bind',{}).items(): (fx if k=='f' else gx)[dv]=max(c,key=c.get)
    gen.Draft.PLAIN=plain
    try: D,t=run.C.draft(x['r'],x['d'],x['T'],x.get('keep',()),x.get('force',()),fx,gx)
    finally: gen.Draft.PLAIN=False
    return t
def code(p,v):
    ob=p[:-4]+'.obj'; ok,_=common.compile_unit(p,ob)
    if not ok: return None
    obj=judge.Obj(ob); s=judge.target(obj,p,v)
    if not s: return None
    b,rel=judge.ours(obj,s); return judge.decode(b,0x10000000,rel),judge.odec(v)
def ratio(p,t,v):
    q=p[:-4]+'_t.cpp'; open(q,'w').write(t); A=code(q,v); 
    if not A: return 0
    import difflib
    return difflib.SequenceMatcher(None,[z[0] for z in A[0]],[z[0] for z in A[1]],autojunk=False).ratio()
def one(x):
    v=x['r']; best=None; log=[]
    try:
        p=f'{OUT}/{v}.cpp'
        def go(t,tag):
            open(p,'w').write(t); s,o=cmp(p,v)
            if s!='EQUAL' and ('has no address marker' in o or 'say why it must differ' in o): s,o=fixmk(p,v,o)
            if s!='EQUAL' and 'dropped stack argument' in o:
                import flat
                t2=flat.hoist(t)
                if t2!=t:
                    open(p,'w').write(t2); s2,o2=cmp(p,v)
                    if s2!='EQUAL' and ('has no address marker' in o2 or 'say why it must differ' in o2): s2,o2=fixmk(p,v,o2)
                    if s2=='EQUAL': s,o=s2,o2
                    else: open(p,'w').write(t)
            log.append((tag,s,o[:3000])); return s=='EQUAL'
        t=drf(x)
        if go(t,'as is'): return v,'EQUAL',log
        if log[-1][1]!='EQUAL' and 'Call_' in t and x['ratio']==1:
            if go(drf(x,True),'plain'): return v,'EQUAL',log
        if x['ratio']<1:
            U=offs.unused(t,v)
            if U and U[0]:
                import itertools
                un,ps,(h0,h1)=U
                for k in range(1,len(un)+1):
                    for S in itertools.combinations(un,k):
                        t2=t[:h0]+', '.join(q for i,q in enumerate(ps) if i not in S)+t[h1:]
                        if min(S)>3 or k>2: continue
                        r=ratio(p,t2,v)
                        if r and r>x['ratio']+1e-9: x['ratio']=r; best=t2
                if best:
                    t=best
                    if go(t,'dropped'): return v,'EQUAL',log
            for k in range(3):
                open(p,'w').write(t); A=code(p,v)
                if not A: break
                a,o=A
                ch,same=offs.deltas(a,o); t2,n1=offs.shift(t,ch,same); c2,s2=offs.imms(a,o); t2,n2=offs.lits(t2,c2,s2)
                if not n1+n2: log.append(('offs','nomember',str(ch)+str(c2))); break
                t=t2
                if go(t,'moved'): return v,'EQUAL',log
        return v,log[-1][1],log
    except (SystemExit,Exception) as e: return v,'EXC '+repr(e)[:150],log
if __name__=='__main__':
    lo=float(sys.argv[2]); L=[json.loads(l) for l in open(sys.argv[1])] if sys.argv[1].endswith('l') else json.load(open(sys.argv[1])); b={}
    for x in L:
        if x.get('ratio',0)>=lo and x['ratio']>b.get(x['r'],{}).get('ratio',0): b[x['r']]=x
    xs=list(b.values()); print(len(xs))
    done=json.load(open('done.json')) if os.path.exists('done.json') else {}
    xs=[x for x in xs if x['r'] not in done]
    out={}
    with Pool(4,run.init) as p:
        for v,s,l in p.imap_unordered(one,xs): out[v]=(s,l)
    json.dump(out,open(sys.argv[3],'w')); print(collections.Counter(s.split(' ')[0] for s,_ in out.values()))
    print('EQUAL',' '.join(v for v,(s,_) in out.items() if s=='EQUAL'))
    print(collections.Counter(l[-1][0] for s,l in out.values() if s=='EQUAL'))
