import sys,os,json,re,collections,csv,time,random,traceback
from multiprocessing import Pool
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import known,uni,gen,judge,cgen
import consistency; gen.Draft.TREE=consistency
_DI=None
def _rd(a,n):
    global _DI
    if _DI is None: _DI=judge.common.Image('/root/image/d2r91923-debug.exe')
    return _DI.read(a,n)
gen.Draft.RD=staticmethod(_rd)
from judge import R,FN,va_key
HOME='/home/claude/s/rfd'; W=HOME+'/w'
s9=gen.s9
def load():
    P=json.load(open(R+'/build/debug91923.json'))['debug']
    pairs={s9(r):s9(v['at']) for r,v in P.items()}
    for f in os.listdir(gen.DBG+'/refs/release'):
        if f.endswith('.cpp'):
            h=open(gen.DBG+'/refs/release/'+f,errors='replace').readline()
            m=re.search(r'Iblis-2R, Release 0x([0-9A-F]{9})',h)
            if m: pairs[m[1]]=f[:-4]
    return pairs
def relcalls():
    c=json.load(open(R+'/build/callgraph.json'))['callees']
    return {s9(k):{s9(x) for x in v} for k,v in c.items()}
def dsizes():
    f=json.load(open(gen.DBG+'/build/functions.json'))['functions']
    it=f.items() if isinstance(f,dict) else ((x[0],dict(size=x[1])) for x in f)
    return {s9(k):(v.get('size') or v.get('length') or 0) for k,v in it}
def names():
    n={}
    for r in csv.DictReader(open(R+'/names.csv',errors='replace')):
        x=r['name']
        if re.fullmatch(r'[A-Za-z_]\w*',x): n[s9(r['address'])]=x
    return n
MAPS=HOME+'/maps.json'
def maps():
    return json.load(open(MAPS)) if os.path.exists(MAPS) else dict(f={},g={})
_HS={}
def has_static(v):
    if v not in _HS:
        t=gen.raw(v) or ''; i=t.upper().rfind('0X'+v.zfill(16)); _HS[v]=bool(re.search(r'\n[ \t]+static (?!const\b|inline\b|__forceinline\b|constexpr\b)[^;=(){]*\w\s*(?:=[^;]*\(|\(|\{|;)',t[max(0,i):]))
    return _HS[v]
def haltin(rva): return any(x[3]==0x14074FB60 for x in judge.odec(rva))
class Ctx:
    nosoft=False
    nofull=False
    asv=None
    known=None
    def __init__(s):
        s.pairs=load(); s.soft=set(maps()['f']); s.calls=relcalls(); s.ds=dsizes(); s.names=names(); m=maps(); m1=json.load(open(HOME+'/s1maps.json')) if os.path.exists(HOME+'/s1maps.json') else dict(f={},g={}); m=dict(f=dict(m1['f'],**m['f']),g=dict(m1['g'],**m['g']))
        s.fmap={d:r for r,(d,x,e) in reversed(json.load(open(HOME+'/p2.json')).items())} if os.path.exists(HOME+'/p2.json') else {}
        if os.path.exists(HOME+'/p3.json'): s.fmap=dict({d:r for r,(d,x,e) in json.load(open(HOME+'/p3.json')).items()},**s.fmap)
        if os.path.exists(HOME+'/bad.json'):
            bad=set(json.load(open(HOME+'/bad.json'))); s.fmap={d:r for d,r in s.fmap.items() if r not in bad}
        s.fmap.update(m['f'])
        if os.path.exists(HOME+'/p5.json'):
            p5=json.load(open(HOME+'/p5.json')); rs=set(p5); s.fmap={d:r for d,r in s.fmap.items() if r not in rs}; s.fmap.update({d:r for r,(d,x,e) in p5.items()})
        s.fmap.update({d:r for r,d in s.pairs.items()});
        s.p6=json.load(open(HOME+'/p6.json')) if os.path.exists(HOME+'/p6.json') else {}; s.fbase=dict(s.fmap); s.fmap.update(s.p6)
        for d,r in (json.load(open(HOME+'/p8.json')) if os.path.exists(HOME+'/p8.json') else {}).items():
            if r: s.fmap[d]=r
            else: s.fmap.pop(d,None)
        s.gmap=dict(json.load(open(HOME+'/p2g.json'))) if os.path.exists(HOME+'/p2g.json') else {}; s.gmap.update(m['g']); s.gmap.pop('149992968',None); s.gmap.update({'149E90AD0':'141D259C0'}); s.known=set(s.fmap.values())|{'14074FB60','14074FF70','1414E7F88','1414DFC2C','1414DFC8C'}
        s.inl={v for v,(z,n) in json.load(open(HOME+'/inl.json')).items() if n>=4 and z>=.6*n} if os.path.exists(HOME+'/inl.json') and not os.environ.get('NOINL') else set()
    def draft(s,*a,**k):
        d,t=s.draft0(*a,**k)
        if t:
            try: t=uni.uni(t)
            except Exception: pass
        return d,t
    def draft0(s,rva,dva,T,keep=(),force=(),fx=None,gx=None,asserts=None):
        # T = base + 10000*flags: 1 without p6.json, 2 small budget, 4 helper asserts kept, 8 known bodies of the callees
        if T>=160000:
            d,t=s.draft0(rva,dva,T-160000,keep,force,fx,gx,asserts); return d,(known.apply(t,rva,known.callees(rva)) or t)
        if T>=80000:
            d,t=s.draft0(rva,dva,T-80000,keep,force,fx,gx,asserts); return d,(known.apply(t,rva) or t)
        fl=T//10000; T%=10000
        fm=s.fbase if fl&1 else s.fmap
        if s.nosoft: fm={d:r for d,r in fm.items() if d not in s.soft}
        if fx: fm=dict(fm,**fx)
        gm=dict(s.gmap,**gx) if gx else s.gmap
        rc=s.calls.get(rva,set()); order={}
        if s.known is None or s.nosoft or fx or fl&1: kn=set(fm.values())
        else: kn=s.known
        full=T<4000 and T not in(40,101) and not s.nofull and not(rc-kn)
        def inline(v,depth):
            r=inline0(v,depth)
            if r: order[v]=min(depth,order.get(v,99))
            return r
        def inline0(v,depth):
            if v in keep: return False
            if v in force: return True
            m=fm.get(v)
            if m in rc: return False
            if gen.raw(v) is None: return False
            sz=gen.length(v)
            if m: return sz<4000
            if v in s.inl and T!=40: return sz<4000
            if not full and has_static(v): return False
            return sz<=(4000 if full else T)
        o=FN.get(va_key(rva),{}).get('size',0) or gen.length(dva)//3
        if cgen.isc(dva):
            d=cgen.CD(rva,dva,fm,gm,s.names.get,inline,budget=gen.length(dva)+12*o+3000); t=d.text(); d.order=order; return d,t
        d=gen.Draft(rva,dva,fm,gm,s.names.get,inline,budget=gen.length(dva)+(4*o+500 if os.environ.get('SMALL') or fl&2 else 12*o+3000))
        asserts=s.asv if asserts is None else asserts
        d.asserts=haltin(rva) if asserts is None else asserts
        d.KEEPAS=bool(fl&4)
        t=d.text(); d.order=order
        return d,t
def compile_all(ps):
    if not ps: return {}
    try: return judge.common.compile_units(ps)
    except (SystemExit,Exception):
        o={}
        for p in ps:
            try: o.update(judge.common.compile_units([p]))
            except (SystemExit,Exception): o[p]=None
        return o
C=None
def job(a):
    """[(rva,dva,T,tag)...] one batch -> results"""
    k,items=a
    d=os.environ.get('WC') or f'{W}/c'; os.makedirs(d,exist_ok=True)
    out=[];srcs={};old={}
    for it in items:
        rva,dva,T=it[:3]; keep,force=(it[3],it[4]) if len(it)>3 else ((),())
        try:
            D,t=C.draft(rva,dva,T,keep,force)
        except gen.Bad as e: out.append(dict(r=rva,d=dva,T=T,err='gen '+str(e)));continue
        except Exception as e: out.append(dict(r=rva,d=dva,T=T,err='EXC '+traceback.format_exc()[-400:]));continue
        p=f'{d}/{rva}_{T}.cpp' if not os.environ.get('WD') else f'{d}/{rva}_{dva}_{T}.cpp'
        if os.path.exists(p[:-4]+'.obj') and os.path.exists(p) and open(p).read()==t: old[p]=p[:-4]+'.obj'
        else: open(p,'w').write(t)
        srcs[p]=(rva,dva,T,D)
    res=compile_all([p for p in srcs if p not in old]); res.update(old)
    for p,(rva,dva,T,D) in srcs.items():
        o=res[p]; x=dict(r=rva,d=dva,T=T,src=p,fail=D.fail,inl=len(D.inl))
        if not o: x['err']='compile'
        else:
            try:
                l=judge.loose(o,p,rva)
                if not l: x['err']='no target'
                else:
                    x.update(size=l['size'],osize=l['osize'],ratio=round(l['ratio'],4),n=l['n'],ua=l['ua'],uo=['%09X'%q for q in l['uo']])
                    b={}
                    for n,c in l['bind'].items():
                        key=judge.undecorate_base(n)
                        e=D.ext.get(key) or D.ext.get(key.split('::')[-1])
                        if e: b[e[0]]=[e[1],{'%09X'%q:w for q,w in c.items()}]
                    x['bind']=b
            except Exception as e: x['err']='judge '+repr(e)[:200]
        out.append(x)
    return out
def unit_ok(d):
    try: return gen.unit(d) is not None
    except Exception: return False
def init():
    global C; C=Ctx()
def run(items,batch=25,procs=4,tag='b',log=None):
    ch=[(f'{tag}{i//batch}',items[i:i+batch]) for i in range(0,len(items),batch)]
    r=[]
    with Pool(procs,init) as p:
        for x in p.imap_unordered(job,ch):
            r+=x
            if log:
                with open(log,'a') as f: f.write(''.join(json.dumps(y)+'\n' for y in x))
    return r
if __name__=='__main__':
    n=int(sys.argv[1]); C=Ctx(); random.seed(5)
    items=[(r,d) for r,d in C.pairs.items() if gen.raw(d) and FN.get(va_key(r),{}).get('size',0)>=40]
    print(len(C.pairs),len(items)); random.shuffle(items)
    t=time.time()
    res=run([(r,d,400) for r,d in items[:n]])
    json.dump(res,open(HOME+'/res.json','w'))
    e=collections.Counter(re.sub(r'\W*[0-9A-F]{9}.*','',x['err'])[:60] for x in res if 'err' in x); print(e,time.time()-t)
    ok=[x for x in res if 'ratio' in x]
    print(len(ok),'size equal',sum(x['size']==x['osize'] for x in ok),'ratio1',sum(x['ratio']==1 for x in ok))
    print(collections.Counter(int(x['ratio']*10) for x in ok))
    print(collections.Counter(re.sub(r'\W*[0-9A-F]{9}.*','',f[1])[:60] for x in ok for f in x['fail']).most_common(15)); print(collections.Counter(f[1] for x in ok for f in x['fail'] if 'argument c' in f[1]).most_common(6))
