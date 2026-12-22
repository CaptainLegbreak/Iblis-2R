# autofix.py VA src out : replace wrong markers (and the names carrying them) with the address the original uses, until equal
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,subprocess,os
v,src,out=sys.argv[1:4]; os.chdir(_R); p='work/%s/'%v
s=open(p+src+'.cpp').read(); env=dict(os.environ); env.pop('TMPDIR',None); r=''
for n in range(14):
    open(p+out+'.cpp','w').write(s)
    r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',p+out+'.cpp'],capture_output=True,text=True,env=env).stdout
    if r.startswith('EQUAL'): break
    m=re.search(r'(\S+) is marked 0x([0-9a-f]+) but the original uses 0x([0-9a-f]+)',r)
    if not m: break
    a,b=m[2].upper().zfill(16),m[3].upper().zfill(16)
    if '0x'+a not in s: break
    s=s.replace('0x'+a,'0x'+b)
    s=re.sub(r'\b((?:sub|g)_)%s\b'%a,r'\g<1>'+b,s)
print(v,n,r[:420].replace('\n',' '))
for n in range(12):
    g=re.search(r'global (\w+) is declared (.+?) here but (.+?) by its decl',r) if 'INCONSISTENT' in r else None
    if g and g[2].endswith('[]') and g[3].endswith('[]'):
        t=g[3][:-2]; t2=re.sub(r'extern [^;\n]*\b%s\[\w*\];'%g[1],'extern %s %s[];'%(t if t!='char' else 'const char',g[1]),s)
        if t2==s: break
        s=t2; open(p+out+'.cpp','w').write(s)
        r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',p+out+'.cpp'],capture_output=True,text=True,env=env).stdout
        if r.startswith('EQUAL') or 'EQUAL' in r[:90]: break
        continue
    m=re.search(r'is declared (.+?) here but (.+?) by its def',r) if 'INCONSISTENT' in r else None
    if not m: break
    a=re.findall(r'[A-Za-z_]\w*',m[1]); b=re.findall(r'[A-Za-z_]\w*',m[2]); d=[(x,y) for x,y in zip(a,b) if x!=y]
    if len(a)!=len(b) or not d or any(re.search(r'\b%s\b'%y,s) for x,y in d): break
    for x,y in d: s=re.sub(r'\b%s\b'%x,y,s)
    open(p+out+'.cpp','w').write(s)
    r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',p+out+'.cpp'],capture_output=True,text=True,env=env).stdout
print('=>',v,re.sub(r'^\(scratch.*\n','',r)[:300].replace('\n',' '))
