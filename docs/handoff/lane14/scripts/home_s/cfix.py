# cfix.py VA [srcname outname]: settle INCONSISTENT names, globals and function prototypes
import sys,re,subprocess,os
os.chdir('/home/claude/iblis-2r')
v=sys.argv[1]; a,b=(sys.argv[2:4]+['candidate','candidate'])[:2] if len(sys.argv)>3 else ('candidate','candidate')
env={k:x for k,x in os.environ.items() if k!='TMPDIR'}
s=open(f'work/{v}/{a}.cpp').read()
BI={'void','char','const','int','unsigned','long','bool','float','short','double','signed','wchar_t','__int64'}
def split(p):
    o=[];d=0;c=''
    for ch in p:
        if ch in '(<': d+=1
        if ch in ')>': d-=1
        if ch==',' and d==0: o.append(c); c=''
        else: c+=ch
    return o+[c] if c or o else []
def sig(t):
    i=t.index('('); return t[:i],split(t[i+1:t.rindex(')')])
def tag(t):
    w=[x for x in re.findall(r'[A-Za-z_][\w:]*',t) if x not in BI]; return w[0] if len(w)==1 else None
def run(s):
    open(f'work/{v}/{b}.cpp','w').write(s)
    return subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',f'work/{v}/{b}.cpp'],capture_output=True,text=True,env=env).stdout
seen=set()
for n in range(12):
    r=run(s)
    if 'INCONSISTENT' not in r or s in seen: break
    seen.add(s); t=s
    for m in re.finditer(r'\.cpp:(\d+): 0x([0-9A-Fa-f]{16}) is ([\w:~]+) in the verified tree',r):
        L=[l for l in t.split('\n') if re.search(r'(?i)//\s*0x0*'+m[2].lstrip('0'),l) and not re.match(r'//\s*0x',l)]
        k=re.search(r'([\w~]+)\s*(?:\(|\[|;)',L[0]) if L else None
        if k and '::' not in m[3]: t=re.sub(r'\b%s\b'%re.escape(k[1]),m[3],t)
    for m in re.finditer(r'(global|function) ([\w:~]+) is declared (.+?) here but (.+?) by its (?:decl|defin)',r):
        kind,nm,h,w=m.groups()
        P=[(h,w)] if kind=='global' else list(zip([sig(h)[0]]+sig(h)[1],[sig(w)[0]]+sig(w)[1]))
        nm2=nm.split('::')[-1]
        dl=[l for l in t.split('\n') if re.search(r'\b%s\b'%re.escape(nm2),l) and re.search(r'//\s*0x',l) and l.rstrip().find(';')>0]
        for x,y in P:
            if x==y: continue
            p,q=tag(x),tag(y)
            if p and q and p!=q and not re.search(r'\b%s\b'%re.escape(q),t) : t=re.sub(r'\b%s\b'%re.escape(p),q,t); continue
            if dl and kind=='function' and p and q: # retag only this declaration
                nl=re.sub(r'\b%s\b'%re.escape(p),q,dl[0]); t=t.replace(dl[0],nl); print('manual?',nm,x,'->',y); continue
            if dl and kind=='global':
                q0=y[:-2] if y.endswith('[]') else y
                fwd=''.join('struct %s;\n'%z for z in re.findall(r'[A-Za-z_]\w*',q0) if z not in BI and not re.search(r'\b%s\b'%z,t))
                pre='static ' if dl[0].lstrip().startswith('static') else 'extern '
                t=t.replace(dl[0],fwd+pre+q0+' '+nm2+('[]' if y.endswith('[]') else '')+';   '+dl[0][dl[0].index('//'):])
                t=re.sub(r'(= |\()%s(?=[;,)])'%nm2,lambda z:z[1]+'(void**)'+nm2 if x.startswith('void*[') else z[0],t); continue
            if dl and kind=='function' and re.match(r'(void\*|void const\*)$',y) and '*' in x:
                i=[j for j,(aa,bb) in enumerate(P) if (aa,bb)==(x,y)][0]-1
                if i>=0:
                    l0=dl[0]; q1=l0.index('(',l0.index(nm2)); e=l0.index(')',q1); ps=split(l0[q1+1:e]); nmx=re.search(r'\b(\w+)\s*$',ps[i]); nn=nmx[1] if nmx and nmx[1] not in BI and re.search(r'[*& ]\s*\w+$',ps[i].strip()) and not ps[i].strip().endswith('*') else ''
                    ps[i]=(' ' if i else '')+('const void* ' if 'const' in y else 'void* ')+nn; t=t.replace(l0,l0[:q1+1]+','.join(ps).rstrip()+l0[e:]); continue
            print('unhandled',nm,x,'->',y)
    if t==s: break
    s=t
print(v,n,' '.join(r.split('\n')[1:5])[:420])
