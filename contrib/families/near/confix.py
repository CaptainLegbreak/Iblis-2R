# confix.py VA in out : settle INCONSISTENT names and global types from match.py's messages
import sys,re,subprocess,os
v,a,b=sys.argv[1:4]; s=open(f'work/{v}/{a}.cpp').read(); env={k:x for k,x in os.environ.items() if k!='TMPDIR'}
for n in range(30):
    open(f'work/{v}/{b}.cpp','w').write(s)
    r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',f'work/{v}/{b}.cpp'],capture_output=True,text=True,env=env).stdout
    if "INCONSISTENT" not in r: break
    t=s
    for m in re.finditer(r'\.cpp:(\d+): 0x([0-9A-Fa-f]{16}) is ([\w:~]+) in the verified tree',r):
        line=[l for l in s.split('\n') if re.search(r'(?i)// 0x'+m[2],l) and not l.startswith('// 0x')]
        if not line: continue
        k=re.search(r'([\w~]+)\s*(?:\(|\[|;)',line[0])
        if k and '::' not in m[3]: t=re.sub(r'\b%s\b'%re.escape(k[1]),m[3],t)
    for m in re.finditer(r'global (\w+) is declared (.+?) here but (.+?) by its decl',r):
        d=re.search(r'^((?:extern|static) ).*\b%s\b(\[\w*\])?;'%m[1],t,re.M)
        if not d: continue
        ty=m[3]; arr=''
        if ty.endswith('[]'): ty=ty[:-2]; arr='[]'
        o=re.findall(r'[A-Za-z_]\w*',m[2]); w=re.findall(r'[A-Za-z_]\w*',ty)
        fwd=''.join(f'struct {x};\n' for x in w if x not in('void','char','const','int','unsigned','long','bool','float','short') and not re.search(r'struct %s\b'%x,t))
        t=t.replace(d[0],fwd+d[1]+ty+' '+m[1]+arr+';'); t=re.sub(r'\b%s = \([^()]*\)'%m[1],lambda q:f'{m[1]} = ({ty})',t)
    if t==s: break
    s=t
print(v,n,' '.join(r.split('\n')[1:6])[:500])
