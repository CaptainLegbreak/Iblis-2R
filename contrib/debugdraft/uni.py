"""uni.py: one symbol for a global that several namespaces of a unit declare (two names look like two variables to the compiler)"""
import re
DEC=re.compile(r'^([ \t]*)extern (?!"C)(const )?([^\n;(){}=]*?[\s*&])(g_[0-9A-F]{9,16})((?:\[\w*\])*);([^\n]*)$',re.M)
WIDE={'AITACTICS_MoveToTarget:2','sub_000000014024D8F0:0'}
def uni(t):
    import wid
    for _ in range(6):
        x=next((x for n,x in wid.wids(t) if n in WIDE),None)
        if x is None: break
        t=x
    return uni0(t)
def uni0(t):
    if 'namespace ' not in t: return t
    # pieces: top-level namespaces and what stands between them
    P=[];i=0
    for m in re.finditer(r'^namespace (\w+)[ \t]*\n?\{',t,re.M):
        if m.start()<i: continue
        d=0;j=t.index('{',m.start())
        for k in re.finditer(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|//[^\n]*|/\*.*?\*/|[{}]',t[j:],re.S):
            if k[0]=='{': d+=1
            elif k[0]=='}':
                d-=1
                if not d: e=j+k.end(); break
        else: return t
        if m.start()>i: P.append(['',t[i:m.start()]])
        P.append([m[1],t[m.start():e]]); i=e
    P.append(['',t[i:]])
    first={}; gone=[]
    for n,(ns,s) in enumerate(P):
        seen={}
        for m in DEC.finditer(s):
            g=m[4]
            if g in seen: seen[g]=None; continue
            seen[g]=m
        for g,m in seen.items():
            if g not in first:
                if m is not None: first[g]=(n,ns,(m[2] or '')+m[3].strip()+m[5])
                continue
            n0,ns0,T0=first[g]
            if m is None or n0==n: continue
            if m[1]: continue
            T=(m[2] or '')+m[3].strip()
            if '[]' in m[5]: ty=None; dim=m[5]
            q='::'+ns0+'::'+g if ns0 else '::'+g
            if T+m[5]==T0 and re.fullmatch(r'(const |unsigned |long |struct )*(int|char|short|long|float|double|bool|void|__int64)( ?\*)*',T): x=q
            elif m[5]: x='(*(%s(*)%s)&%s)'%(T,m[5],q)
            else: x='(*(%s*)&%s)'%(T,q)
            m=next((z for z in DEC.finditer(s) if z[4]==g),None)
            if not m: continue
            a=s[:m.start()]; b=s[m.end():]
            gone.append((n,ns+'::'+g if ns else '',g,x))
            f=lambda z:re.sub(r'(?<![\w:.>])'+g+r'\b',lambda _:x,z)
            keep=[]
            def cm(z): keep.append(z[0]); return '\0%d\0'%(len(keep)-1)
            b=re.sub(r'//[^\n]*|"(?:[^"\\\n]|\\.)*"',cm,b); b=f(b); b=re.sub('\0(\\d+)\0',lambda z:keep[int(z[1])],b)
            s=a.rstrip('\n')+b if b.startswith('\n') else a+b
        P[n][1]=s
    for n,q,g,x in gone:
        for k in range(n+1,len(P)):
            if q: P[k][1]=re.sub(r'(?<!\w)(?:::)?'+q+r'\b',lambda _:x,P[k][1])
            elif not P[k][0]: P[k][1]=re.sub(r'(?<![\w:.>])(?:::)?'+g+r'\b',lambda _:x,P[k][1])
            else: P[k][1]=re.sub(r'(?<![\w:.>])::'+g+r'\b',lambda _:x,P[k][1])
    return ''.join(s for _,s in P)
if __name__=='__main__':
    import sys,json,os,run as RR,judge
    B=[]; done=json.load(open('done.json'))
    for y in json.load(open('best.json')):
        if y['ratio']<float(sys.argv[1]) or y['ratio']>=1 or y['r'] in done or y['osize']>1500: continue
        s=y.get('src') or ''
        if s[:1]=='/' and len(s)<200:
            try: s=open(s).read()
            except Exception: continue
        u=uni(s)
        if u!=s: B.append((y['r'],y['ratio'],s,u))
    print(len(B)); RR.init(); os.makedirs('/tmp/uni',exist_ok=True)
    def rat(ps,v):
        o=RR.compile_all(ps); r=[]
        for p in ps:
            try: r.append(round(judge.loose(o[p],p,v)['ratio'],3))
            except Exception as e: r.append(repr(e)[:60])
        return r
    for v,q,s,u in B[:int(sys.argv[2])]:
        a,b=f'/tmp/uni/{v}_a.cpp',f'/tmp/uni/{v}_b.cpp'; open(a,'w').write(s); open(b,'w').write(u); print(v,round(q,3),*rat([a,b],v),flush=True)
