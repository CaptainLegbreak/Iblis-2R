# lib.py: extra edits and a one-shot tester
import sys,re,os; sys.path.insert(0,'/root/pcre'); import gen as G, multi as M, subprocess
def fbody(t,fn):
    """(start,end) of function fn's definition body in t"""
    for m in re.finditer(r'\b%s\s*\([^;{]*?\)\s*\{'%re.escape(fn),t):
        i=m.end(); d=1
        while d: 
            c=t[i]; d+= (c=='{')-(c=='}'); i+=1
        return m.start(),i
    raise KeyError(fn)
def keepcall(name,sites):
    """name's body is inlined by the link at some calls only: sites [(function,[n..])] keep calling the recorded function"""
    def f(t):
        a=G.FN[name]; e=G.est(a) or 'sub_%016X'%a
        if e==name: e='sub_%016X'%a
        for fn,ns in sites:
            fn=fn if re.search(r'\b%s\s*\('%fn,t) else fn
            s,z=fbody(t,fn); b=t[s:z]; k=[-1]
            def r(m):
                k[0]+=1
                return e+m[0][len(name):] if k[0] in ns else m[0]
            b=re.sub(r'\b%s\s*\('%name,r,b); t=t[:s]+b+t[z:]
        # prototype before the first function
        m=re.search(r'^static (?:__forceinline |__declspec\(noinline\) )?([^\n]*\b%s\([^\n]*\))$'%name,t,re.M); h=re.sub(r'\b%s\b'%name,e,m[1])
        p='// The link inlined %s at some calls and kept it as a call at others; those use the recorded function.\n%s;   // 0x%016X\n'%(name,h,a)
        if G.REG['functions'].get('0x%016X'%a): p+="// iblis: differs this is PCRE's own prototype; the record names the types its own way\n"
        i=min([t.find('\n'+x) for x in ('static ','// 0x') if t.find('\n'+x)>0]); 
        i=re.search(r'\n(?=\n(?:// 0x|static )[^;]*?\{)',t).start()
        return t[:i]+'\n'+p+t[i:]
    return f
def chain(*fs):
    def f(t):
        for g in fs:
            if g: t=g(t)
        return t
    return f
def sub1(old,new,n=1):
    def f(t):
        assert t.count(old)>=1,('not found',old)
        return t.replace(old,new,n) if n else t.replace(old,new)
    return f
def rec(n,nat=False,seen=None):
    pass
def try_(n,tag,**kw):
    r=M.one((n,tag,kw)); print(r[1],n,tag,r[3],r[4]); sys.stdout.flush(); return r
