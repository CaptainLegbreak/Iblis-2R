"""A callee the Debug source declares void although a caller uses what it returns: hand on the value of its last call, or leave it unset."""
import re
W=re.compile(r'^static __forceinline (?P<R>[^\n(]*?)\b(?P<n>\w+)\((?P<p>[^\n]*?)\) \{ (?P<c>(?:dbg_\w+::)?[\w]+)\((?P<a>[^\n]*)\); return \((?P<R2>[^)\n]*)\)0; \}$',re.M)
NSR=re.compile(r'^namespace (dbg_\w+) \{$',re.M)
def close(t,i):
    d=0
    for k in range(i,len(t)):
        if t[k]=='{': d+=1
        elif t[k]=='}':
            d-=1
            if d==0: return k
    return -1
def cast(R):
    R=R.strip()
    if '*' in R or R in('bool','unsigned char','char','short','unsigned short','int','unsigned int','long long','unsigned long long'): return R
    return None
class V:
    def __init__(s,t):
        s.t=t; s.memo={}; s.edits=[]; s.busy=set()
        s.ns={}
        for m in NSR.finditer(t):
            e=t.find('\n}\n',m.end()); e=close(t,m.end()-1); s.ns.setdefault(m[1],[]).append((m.end(),e))
    def spans(s,ns):
        if ns: return s.ns.get(ns,[])
        out=[];p=0
        for a,b in sorted(x for L in s.ns.values() for x in L):
            out.append((p,a)); p=max(p,b)
        out.append((p,len(s.t))); return out
    def value(s,ns,fn,R):
        """make ns::fn return R; False when its last statement is no call"""
        k=(ns,fn)
        if k in s.memo: return s.memo[k] and (s.memo[k]==R or '*' in s.memo[k] and '*' in R)
        if k in s.busy: return False
        s.busy.add(k)
        r=s._v(ns,fn,R); s.memo[k]=R if r else False
        if r: s.edits+=r
        return bool(r)
    def _v(s,ns,fn,R):
        t=s.t
        for a,b in s.spans(ns):
            # wrapper on one line
            m=re.compile(r'^static __forceinline void '+re.escape(fn)+r'\([^\n]*\) \{ ((?:dbg_\w+::)?\w+)\(([^\n]*)\); \}$',re.M).search(t,a,b)
            if m:
                q=m[1].split('::'); n2=q[0] if len(q)>1 else ns
                if not s.value(n2,q[-1],R): return None
                i=m.start()+len('static __forceinline '); j=m.start(1)
                return [(i,i+4,R),(j,j,f'return ({R})')]
            m=re.compile(r'^static __forceinline void '+re.escape(fn)+r'\([^\n]*\)\n\{\n',re.M).search(t,a,b)
            if m:
                e=close(t,m.end()-2); body=t[m.end():e]
                l=re.search(r'\n?([ \t]+)(\w+)\(((?:[^;"]|"(?:[^"\\]|\\.)*")*)\);\n$',body)
                if not l or body[:l.start(1)].count('{')!=body[:l.start(1)].count('}') or len(l[1].expandtabs())!=4: return None
                pr=body[:l.start(1)].rstrip().split('\n')[-1].strip()
                if re.match(r'(if|for|while|else)\b',pr) and not pr.endswith((';','}')): return None
                if l[2] in('if','for','while','switch','return') or l[2].isupper() or not s.value(ns,l[2],R): return None
                i=m.start()+len('static __forceinline '); j=m.end()+l.start(2)
                out=[(i,i+4,R),(j,j,f'return ({R})')]
                for x in re.finditer(r'(?<!\w)return;',body): out.append((m.end()+x.start(),m.end()+x.end(),f'return ({R})0;'))
                return out
            m=re.compile(r'^void '+re.escape(fn)+r'\([^\n{]*\);(?P<c>[ \t]*//[^\n]*)?\n(?P<d>// iblis: differs[^\n]*\n)?',re.M).search(t,a,b)
            if m:
                o=[(m.start(),m.start()+4,R)]
                if m['c'] and not m['d']: o.append((m.end(),m.end(),'// iblis: differs the caller uses what it returns\n'))
                return o
        for a,b in s.spans(ns):
            m=re.compile(r'^(?:static __forceinline )?((?:const |unsigned |struct )*[\w:]+(?: const)?[ \*]+)'+re.escape(fn)+r'\([^\n]*\)(?:;| \{|\n\{)',re.M).search(t,a,b)
            if m and m[1].strip() not in('void','return','else') and cast(m[1]) and cast(m[1])!='bool' and ('*' in m[1])==('*' in R): return [(0,0,'')]
        return None
import os
MODE=os.environ.get('FV','12')
def fix(t,mode=None):
    MD=MODE if mode is None else mode
    if not MD: return t,[0,0]
    v=V(t); n=[0,0]
    for m in W.finditer(t):
        R=cast(m['R2']); R='void*' if R and '*' in R else R; nm=m['n']; used=False
        for u in re.finditer(r'^([^\n]*?)(?<![\w:])'+re.escape(nm)+r'\(',t[m.end():m.end()+200000],re.M):
            p=u[1]
            if 'forceinline' in p: break
            if p.strip()=='' or re.match(r'\s*(else|\(void\)|if \([^\n]*\))\s*$',p): continue
            used=True; break
        if not used: continue
        q=m['c'].split('::'); n0=q[0] if len(q)>1 else None
        if n0 is None:
            for k,L in v.ns.items():
                if any(a<=m.start()<b for a,b in L): n0=k
        r=m.start('c'); e=m.end()
        if '1' in MD and R and v.value(n0,q[-1],R):
            n[0]+=1; v.edits+=[(r,r,f'return ({m["R2"]})'),(t.rfind('; return (',0,e),e,'; }')]
        elif '2' in MD:
            k=m['R2'].strip(); 
            if k.startswith('const ') and '*' not in k: k=k[6:]
            if '(' in k or '&' in k: continue
            n[1]+=1; v.edits+=[(r,r,f'{k} r_; '),(t.rfind('; return (',0,e),e,'; return r_; }')]
    out=[];p=0
    for a,b,x in sorted(set(v.edits)):
        if a<p: continue
        out+=[t[p:a],x]; p=b
    return ''.join(out)+t[p:],n
if __name__=='__main__':
    import sys
    t,n=fix(open(sys.argv[1]).read()); open(sys.argv[2],'w').write(t); print(n)
