# random real changes to sources that now match: every one must differ
import sys,os,re,random; root,v=sys.argv[1],sys.argv[2]; sys.path.insert(0,root+'/tools'); sys.path.insert(0,'/tmp/sa'); os.chdir(root)
from common import *
import match,stackargs,consistency
img=Image(settings()['image'])
sys.argv=[sys.argv[0],root,*sys.argv[2:]]
from importlib import util
sp=util.spec_from_file_location('lr','/tmp/sa/layrun.py'); lr=util.module_from_spec(sp); sp.loader.exec_module(lr)
s=open(lr.src(v),errors='replace').read(); code=stackargs.blank(s); m=re.search(r'(?m)^// 0x0*%s\b.*$'%v,s); i=code.index('{',m.end()) if '{' in code[m.end():] else code.index('{')
M=[]
for m in re.finditer(r'(?<![\w.])(0x[0-9A-Fa-f]+|\d+)\b',code[i:]):
    n=int(m[1],0) if not re.fullmatch(r'0\d+',m[1]) else 0
    M.append((s[:i+m.start()]+str(n+1)+s[i+m.end():],'%s+1'%m[1]))
for a,b in ((' < ',' <= '),(' > ',' >= '),(' == ',' != '),(' != ',' == '),('++','--'),(' && ',' || '),(' + ',' - '),('return ','return !'),('if (','if (!')):
    for m in re.finditer(re.escape(a),code[i:]): M.append((s[:i+m.start()]+b+s[i+m.end():],a+'->'+b))
for m in re.finditer(r'\n[ \t]+([^\n{}]+;)(?=\n)',s[i:]): M.append((s[:i+m.start(1)]+';'+s[i+m.end(1):],'drop '+m[1][:60]))
random.seed(5); random.shuffle(M); c={}
d='/tmp/sa/LF/%s_%s'%(os.path.basename(root),v); os.makedirs(d,exist_ok=True)
import time; t0=time.time(); 
for t,w in M:
    if time.time()-t0>80: break
    open(d+'/candidate.cpp','w').write(t); r=match.run_build('0x'+v,d+'/candidate.cpp',img,False,'unit'); c[r['status']]=c.get(r['status'],0)+1
    if r['status'] in('EQUAL','INCONSISTENT'): print('EQUAL!',v,w,r['ltcg'][:1])
print(os.path.basename(root),v,len(M),c)
