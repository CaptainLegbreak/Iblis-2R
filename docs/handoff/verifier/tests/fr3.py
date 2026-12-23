import sys,os,re,random,time; root,v,T,mode=sys.argv[1],sys.argv[2],float(sys.argv[3]),sys.argv[4]; sys.path.insert(0,root+'/tools'); os.chdir(root)
import headers
headers.CACHE=headers.CACHE+'.fr'+v
from common import *
import match,stackargs
img=Image(settings()['image'])
s=open('/mnt/project-files/d2r/lane13/stackroom/%s.cpp'%v,errors='replace').read()
d='/tmp/sa/FR/%s_%s'%(os.path.basename(root),v); os.makedirs(d,exist_ok=True); open(d+'/candidate.cpp','w').write(s)
run=lambda: match.run_build('0x'+v,d+'/candidate.cpp',img,False,'unit')
r=run(); print(v,os.path.basename(root),r['status'],[(x['callee'][-9:],x['argument'],x['removed'][-14:]) for x in r['ltcg']],r['problems'][-1][:150] if r['status']!='EQUAL' and r['problems'] else '')
if mode=='mut' and r['status']=='EQUAL':
    code=stackargs.blank(s); m=re.search(r'(?m)^// 0x0*%s\b.*$'%v,s); i=code.index('{',m.end()) if m and '{' in code[m.end():] else code.rindex('{\n',0,m.start() if m else None); M=[]
    for m in re.finditer(r'(?<![\w.])(0x[0-9A-Fa-f]+|\d+)\b',code[i:]):
        M.append((s[:i+m.start()]+str(int(m[1],0)+1)+s[i+m.end():],'%s+1 @%d'%(m[1],m.start())))
    for a,b in ((' < ',' <= '),(' == ',' != '),(' != ',' == '),(' && ',' || '),(' || ',' && '),(' + ',' - '),('return ','return !'),('if (','if (!')):
        for m in re.finditer(re.escape(a),code[i:]): M.append((s[:i+m.start()]+b+s[i+m.end():],a+'->'+b))
    for m in re.finditer(r'\n[ \t]+([^\n{}]+;)(?=\n)',s[i:]): M.append((s[:i+m.start(1)]+';'+s[i+m.end(1):],'drop '+m[1][:60]))
    j=s.index('\n',i)+1; M+= [(s[:j]+'    volatile char aPad[16]; aPad[0]=1;\n'+s[j:],'extra local'),(s[:j]+'    long long aPad[2]; extern void Use(void*); if (0) Use(aPad);\n'+s[j:],'dead local')]
    random.seed(5); random.shuffle(M); t0=time.time(); c={}
    for t,w in M:
        if time.time()-t0>T: break
        open(d+'/candidate.cpp','w').write(t); r=run(); c[r['status']]=c.get(r['status'],0)+1
        if r['status'] in('EQUAL','INCONSISTENT'): print('   EQUAL!',v,w)
    print('  ',v,len(M),c)
