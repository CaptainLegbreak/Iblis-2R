"""calleesweep.py OUT PROCS LIST : copies the verified body of called functions into the unit (static noinline, in a namespace of its own) so the compiler knows their register use"""
import sys,os,json,re,shutil,struct,glob; sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp
R='/home/claude/iblis-2r'
def split(a):
    o=[];d=0;c=''
    for ch in a:
        if ch in '(<[{': d+=1
        if ch in ')>]}': d-=1
        if ch==',' and d==0: o.append(c.strip()); c=''
        else: c+=ch
    if c.strip(): o.append(c.strip())
    return [] if o==['void'] else o
KW={'int','char','long','short','float','double','bool','unsigned','signed','void','const','__int64','volatile','wchar_t'}
def ptype(p):
    p=re.sub(r'\s*=\s*[^,]*$','',p).strip()
    if '(' in p or '[' in p or p=='...': return None
    m=re.fullmatch(r'(.*[\s\*&])(\w+)',p)
    if m and m[2] not in KW and m[1].strip() not in('const','struct','unsigned','class','volatile','const struct'): return m[1].strip()
    return p
def cast(t1,t2,a):
    r1=t1.endswith('&'); r2=t2.endswith('&')
    if r2: return '(%s)%s'%(t2,a if r1 else '*'+a) 
    if r1: return '(%s)&%s'%(t2,a) if t2.endswith('*') else '(%s)%s'%(t2,a)
    return '(%s)%s'%(t2,a)
def callee(c):
    for q in('matched','submitted'):
        f=glob.glob(f'{R}/queue/{q}/{c}/candidate.cpp')
        if f: return open(f[0],errors='replace').read().replace('\r','')
def merge(s,c):
    """s with callee c defined in it, or None"""
    m=re.search(r'(?m)^([^\S\n]*)((?:extern\s+)?(?!return\b|typedef\b|static\b|template\b)[\w:\*&<> ]+?[\s\*&])(\w+)\(([^;{}]*)\)\s*;[^\S\n]*//[^\n]*0x0*%s\b[^\n]*\n(?:[^\S\n]*// iblis: differs[^\n]*\n)?'%c,s,re.I)
    if not m or m[1]: return None
    src=callee(c)
    if not src: return None
    ret,name,args=m[2].replace('extern ','').strip(),m[3],split(m[4])
    d=re.search(r'(//[^\n]*0x0*%s\b[^\n]*\n(?:\s*//[^\n]*\n)*)((?:static |inline |__declspec\(noinline\) |extern "C" )*)([\w:\*&<> ]+?[\s\*&])(\w+)\(([^;{}]*)\)\s*(?:noexcept\s*)?\{'%c,src,re.I)
    if not d or 'extern "C"' in d[2]: return None
    ret2,name2,args2=d[3].strip(),d[4],split(d[5])
    if len(args2)<len(args): return None
    T1=[ptype(x) for x in args]; T2=[ptype(x) for x in args2]
    if None in T1 or None in T2: return None
    if ret2=='void' and ret!='void': return None
    simple=lambda t: t.endswith('*') or t.endswith('&') or set(re.sub(r'\W+',' ',t).split())<=KW
    if not simple(ret) or not simple(ret2): return None
    for a,b in zip(T1,T2):
        if simple(a)!=simple(b): return None
        if not simple(a): return None
    body=src[:d.start(2)]+'static __declspec(noinline) '+src[d.start(3):]
    # forward declarations of it inside its own source stay legal; hoist includes and flags
    inc=re.findall(r'(?m)^\s*#\s*include[^\n]*\n',body); body=re.sub(r'(?m)^\s*#\s*include[^\n]*\n','',body)
    fl=[x for x in re.findall(r'(?m)^\s*// iblis: (?:std|eh)[^\n]*\n',body)]; body=re.sub(r'(?m)^\s*// iblis: (?:std|eh)[^\n]*\n','',body)
    if any('eh' in x for x in fl): return None
    ns='callee_'+c
    td=''.join('typedef %s %s_T%d;\n'%(t,ns,i) for i,t in enumerate(T1))
    pa=', '.join('%s_T%d a%d'%(ns,i,i) for i in range(len(T1)))
    ca=[cast(t1,t2,'a%d'%i) for i,(t1,t2) in enumerate(zip(T1,T2))]+['0']*(len(T2)-len(T1))
    if len(T2)>len(T1): return None
    rr='' if ret=='void' else 'return '
    if ret=='void': cv='%s(%s)'%(name2,', '.join(ca))
    elif ret.endswith('&') : cv='(%s)%s(%s)'%(ret,'' if ret2.endswith('&') else '*',''); return None
    elif ret2.endswith('&'): cv='(%s_R)&%s(%s)'%(ns,name2,', '.join(ca))
    else: cv='(%s_R)%s(%s)'%(ns,name2,', '.join(ca))
    new=td+('typedef %s %s_R;\n'%(ret,ns))+'namespace %s\n{\n%s\nstatic __forceinline %s_R Call_(%s) { %s%s; }\n}\nstatic __forceinline %s_R %s(%s) { %s%s::Call_(%s); }\n'%(ns,body.strip('\n'),ns,pa,rr,cv,ns,'Call_'+c,pa,rr,ns,', '.join('a%d'%i for i in range(len(T1))))
    s=re.sub(r'\b%s(?=\s*\()'%name,'Call_'+c,s[:m.start()])+new+re.sub(r'\b%s(?=\s*\()'%name,'Call_'+c,s[m.end():])
    k=re.match(r'(?:\s*//[^\n]*\n)*',s).end()
    add=''.join(x for x in dict.fromkeys(inc) if x.strip() not in s)
    if any('c++17' in x for x in fl) and 'std:c++17' not in s: s='// iblis: std:c++17\n'+s; k+=len('// iblis: std:c++17\n')
    return s[:k]+add+s[k:]
def work(v):
    if os.path.exists('/root/s/perm/STOP'): return None
    from perm import evalb,Target,markers,final
    import score
    if any(os.path.isdir(f'{R}/queue/{q}/{v}') for q in('matched','submitted')): return dict(va=v,skip=1)
    p=None
    for n in (f'{R}/work/{v}/pfx.cpp',f'{R}/work/{v}/mem.cpp',f'{R}/queue/attempted/{v}/best.cpp'):
        if os.path.exists(n): p=n; break
    if not p: return dict(va=v,skip=2)
    t=open(p,errors='replace').read().replace('\r',''); d=f'/root/s/perm/w/c{v}'; os.makedirs(d,exist_ok=True)
    try:
        TT=Target('0x'+v); a=TT.va; b=score.rd(a,TT.size)
        cs=['%X'%x for x in dict.fromkeys(a+i+5+struct.unpack_from('<i',b,i+1)[0] for i in range(len(b)-4) if b[i]==0xE8)]
        cs=[c for c in cs if c!=v and callee(c)]
        if not cs: return dict(va=v,n=0)
        open(d+'/b.cpp','w').write(t); dr=markers(d+'/b.cpp'); s=t; used=[]; cur=b0=None; n=0; bad=0
        for rnd in range(6):
            C=[(c,merge(s,c)) for c in cs if c not in used]; C=[(c,x) for c,x in C if x]
            if rnd==0 and len(C)>1:
                u=s;w=[]
                for c,_ in C:
                    y=merge(u,c)
                    if y: u=y; w.append(c)
                C.append(('+'.join(w),u))
            if not C: break
            sc=evalb(TT,d,([s] if cur is None else [])+[x for _,x in C],dr)
            if cur is None: cur=b0=sc.pop(0)
            n+=len(C); bad+=sum(z>=9999 for z in sc); k=min(range(len(C)),key=lambda i:sc[i])
            if sc[k]>=cur: break
            cur,s=sc[k],C[k][1]; used+=C[k][0].split('+')
        r=dict(va=v,b0=b0,best=cur,n=n,bad=bad,cs=len(cs),used=used)
        if cur is not None and cur<b0:
            os.makedirs(f'{R}/work/{v}',exist_ok=True); open(f'{R}/work/{v}/cal.cpp','w').write(s)
            if cur<=0.05: f=final(v,s); r['res']=' '.join([f[0]]+f[1][:2])[:300]
        return r
    except (Exception,SystemExit) as e: return dict(va=v,err=repr(e)[:150])
    finally: shutil.rmtree(d,ignore_errors=True)
if __name__=='__main__':
    out,pr,lf=sys.argv[1:4]; L=open(lf).read().split(); done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    L=[v for v in dict.fromkeys(L) if v not in done and v!='-']
    with mp.Pool(int(pr),maxtasksperchild=30) as p, open(out,'a') as f:
        for r in p.imap_unordered(work,L):
            if r: f.write(json.dumps(r)+'\n'); f.flush()
