# slice.py: cuts one function out of PCRE 8.41's published source, with exactly the declarations it needs
import re,os,sys,pickle
R='/root/pcre/s8.41'
CFG=dict(SUPPORT_UTF='1',SUPPORT_UCP='1',SUPPORT_JIT='1',SUPPORT_PCRE8='1',PCRE_STATIC='1',HAVE_MEMMOVE='1',HAVE_STRERROR='1',HAVE_LIMITS_H='1',
 HAVE_STDLIB_H='1',HAVE_STRING_H='1',HAVE_CONFIG_H='1',_WIN32='1',_WIN64='1',_M_X64='100',_M_AMD64='100',_MSC_VER='1928',USHRT_MAX='65535',SHRT_MAX='32767',UINT_MAX='4294967295',INT_MAX='2147483647',ULONG_MAX='4294967295',LONG_MAX='2147483647')
ID=re.compile(r'[A-Za-z_]\w*')
def strip_comments(s):
    # comments -> same number of newlines
    out=[];i=0;n=len(s)
    while i<n:
        c=s[i]
        if c in '"\'':
            j=i+1
            while s[j]!=c: j+=2 if s[j]=='\\' else 1
            out.append(s[i:j+1]); i=j+1
        elif s.startswith('/*',i):
            j=s.index('*/',i)+2; out.append(' '+'\n'*s.count('\n',i,j)); i=j
        elif s.startswith('//',i):
            j=s.find('\n',i); j=n if j<0 else j; i=j
        else: out.append(c); i+=1
    return ''.join(out)
def strip_comments_pos(raw):
    # position of the opening brace of a function body in the raw text
    i=0;n=len(raw)
    while i<n:
        if raw.startswith('/*',i): i=raw.index('*/',i)+2; continue
        if raw[i]=='{': return i
        i+=1
class CPP:
    def __init__(self,cfg): self.m=dict(cfg); self.fm=set(); self.out=[]; self.inc=set()
    def ev(self,e):
        e=re.sub(r'defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)',lambda x:'1' if (x[1] or x[2]) in self.m or (x[1] or x[2]) in self.fm else '0',e)
        for _ in range(20):
            e2=ID.sub(lambda x:'('+self.m[x[0]]+')' if x[0] in self.m and self.m[x[0]].strip() else x[0],e)
            if e2==e: break
            e=e2
        e=re.sub(r'\b(0[xX][0-9a-fA-F]+|\d+)[uUlL]+\b',r'\1',e)
        e=ID.sub('0',re.sub(r'\b0[xX]([0-9a-fA-F]+)',lambda x:str(int(x[1],16)),e))
        e=e.replace('&&',' and ').replace('||',' or '); e=re.sub(r'!(?!=)',' not ',e); e=e.replace('/','//')
        return bool(eval(e))
    def run(self,path):
        s=open(path,errors='replace').read(); L=s.split('\n'); st=[]; i=0; incom=False
        f=os.path.relpath(path,R)
        clean=strip_comments(s).split('\n')
        while i<len(L):
            c=clean[i]; j=i
            if re.match(r'\s*#',c):
                while clean[j].rstrip().endswith('\\'): j+=1
                d=' '.join(x.rstrip().rstrip('\\') for x in clean[i:j+1]); m=re.match(r'\s*#\s*(\w+)\s*(.*)',d,re.S)
                raw='\n'.join(L[i:j+1]); act=all(x[0] for x in st); k,a=(m[1],m[2].strip()) if m else ('','')
                if k in('if','ifdef','ifndef'):
                    if act: v=self.ev(a) if k=='if' else ((a.split()[0] in self.m or a.split()[0] in self.fm)==(k=='ifdef'))
                    else: v=False
                    st.append([v,v or not act])
                elif k=='elif':
                    t=st[-1]; p=all(x[0] for x in st[:-1])
                    if t[1]: t[0]=False
                    elif p and self.ev(a): t[0]=t[1]=True
                elif k=='else': t=st[-1]; t[0]=not t[1]; t[1]=True
                elif k=='endif': st.pop()
                elif act:
                    if k=='include':
                        q=re.match(r'"([^"]+)"',a)
                        if q:
                            for b in(os.path.dirname(path),R,R+'/sljit'):
                                p=os.path.join(b,q[1])
                                if q[1]=='pcre.h': p=R+'/pcre.h.generic'
                                if q[1]=='config.h': p=R+'/config.h.generic'
                                if os.path.exists(p): self.run(p); break
                            else: print('no include',q[1])
                        else: self.out.append(('I',a,f,i))
                    elif k=='define':
                        nm=ID.match(a)[0]; rest=a[len(nm):]
                        if rest.startswith('('): self.fm.add(nm); self.m.pop(nm,None)
                        else: self.m[nm]=rest.strip()
                        self.out.append(('D',raw,f,i,nm,clean_define(raw)))
                    elif k=='undef':
                        nm=a.split()[0]; self.m.pop(nm,None); self.fm.discard(nm); self.out.append(('U',raw,f,i,nm))
                    elif k=='pragma': self.out.append(('P',raw,f,i))
                i=j+1; continue
            if all(x[0] for x in st): self.out.append(('T',L[i],f,i,c))
            i+=1
        return self
def clean_define(raw): return strip_comments(raw)
class Item:
    __slots__='kind names text clean file line refs body'.split()
def items(path):
    c=CPP(CFG).run(path); out=[]; buf=[];cb=[];d=0
    def flush():
        nonlocal buf,cb
        t='\n'.join(x[1] for x in buf); cl='\n'.join(cb)
        if cl.strip():
            it=Item(); it.kind='C'; it.text=t; it.clean=cl; it.file=buf[0][2]; it.line=buf[0][3]; out.append(it)
        buf=[];cb=[]
    pend=[]
    for x in c.out:
        if x[0]=='T':
            cl=x[4]
            if not cl.strip() and not buf: continue
            # split line at top-level ; or }
            buf.append(x); cb.append(cl); t=re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'','""',cl)
            for ch in t:
                if ch in '{([': d+=1
                elif ch in '})]': d-=1
            s=t.rstrip()
            if d==0 and s and (s.endswith(';') or (s.endswith('}') and is_func('\n'.join(cb)))): flush()
        else:
            if buf and d>0:
                buf.append(x); cb.append(''); continue      # a #define inside a body stays there
            it=Item(); it.kind=x[0]; it.text=x[1]; it.file=x[2]; it.line=x[3]; it.clean=x[5] if x[0]=='D' else x[1]; it.names=[x[4]] if x[0] in 'DU' else []
            if buf: pend.append(it)     # directive between declarator pieces
            else: out.append(it)
        if not buf and pend: out+=pend; pend=[]
    if buf: flush()
    for it in out:
        if it.kind=='C': it.names,it.body=names_of(it.clean)
        else: it.body=False
        cl=re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'','""',it.clean)
        cl=re.sub(r'\bPRIV\s*\(\s*(\w+)\s*\)',r'_pcre_\1',cl); cl=re.sub(r'\bPUBL\s*\(\s*(\w+)\s*\)',r'pcre_\1',cl)
        it.refs=set(ID.findall(cl))-set(it.names)
        if re.search(r'\bPRIV\s*\(',it.clean): it.refs.add('PRIV')
        if re.search(r'\bPUBL\s*\(',it.clean): it.refs.add('PUBL')
    return out
def is_func(cl):
    h=cl.split('{',1)[0]
    return bool(re.search(r'\)\s*$',h)) and not re.match(r'\s*(typedef|struct\s+\w*\s*$|enum|union)',h)
def names_of(cl):
    s=re.sub(r'\bPRIV\s*\(\s*(\w+)\s*\)',r'_pcre_\1',cl).strip()
    s=re.sub(r'"(?:\\.|[^"\\])*"','""',s)
    if is_func(cl):
        h=s.split('{',1)[0]; h=re.sub(r'\bSLJIT_FUNC_ATTRIBUTE\b|\bPCRE_CALL_CONVENTION\b','',h)
        m=re.search(r'(\w+)\s*\(',h[h.index('\n') if 0 else 0:]); return [m[1]],True
    N=[]
    if s.startswith('typedef'):
        t=re.sub(r'\{.*\}','{}',s,flags=re.S)
        m=re.search(r'\(\s*(?:\w+\s+)?\*\s*(\w+)\s*\)\s*\(',t)
        if m: N.append(m[1])
        else:
            for part in t.rstrip(';').split(','):
                q=ID.findall(re.sub(r'\[.*?\]','',part)); 
                if q: N.append(q[-1])
        q=re.search(r'\b(?:struct|union|enum)\s+(\w+)\s*\{',s)
        if q: N.append(q[1])
        if re.search(r'\benum\b',s): N+=enumn(s)
        return N,False
    if re.match(r'(struct|union)\s+\w+\s*(\{|;)',s): return [ID.findall(s)[1]],'{' in s
    if s.startswith('enum'): return enumn(s),False
    t=re.sub(r'=\s*\{.*\}','=X',s,flags=re.S); t=re.sub(r'\{.*\}','{}',t,flags=re.S)
    m=re.match(r'[^({=]*\(\s*(?:PCRE_CALL_CONVENTION\s*)?\*\s*(\w+)\s*\)\s*\(',t)
    if m: return [m[1]],False
    m=re.search(r'(\w+)\s*\(',re.sub(r'\bSLJIT_FUNC_ATTRIBUTE\b|\bPCRE_CALL_CONVENTION\b','',t))
    if m and '=' not in t.split('(')[0]: return [m[1]],False
    m=re.search(r'\(\s*\*\s*(\w+)\s*\)',t)
    if m: return [m[1]],False
    N=[]
    for part in re.split(r',(?![^\[]*\])',t.rstrip(';')):
        q=ID.findall(re.sub(r'\[.*?\]|=.*','',part,flags=re.S)); 
        if q: N.append(q[-1])
    return N,'=' in s
def enumn(s):
    b=s[s.index('{')+1:s.rindex('}')]; return [ID.search(x)[0] for x in b.split(',') if ID.search(x)]
if __name__=='__main__':
    for f in('pcre_compile.c','pcre_jit_compile.c','pcre_exec.c'):
        I=items(R+'/'+f); print(f,len(I),[i.names for i in I if i.body is True and i.kind=='C' and is_func(i.clean)][:200])
        print([ (i.kind,i.names,i.clean[:60]) for i in I if i.kind=='C' and not i.names][:10])
