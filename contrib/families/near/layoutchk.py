# layoutchk.py FILE:VA... : structs defined here whose name another verified or submitted unit defines with different members
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,glob,collections,pickle,os
def structs(s):
    s=re.sub(r'//[^\n]*','',s); o={}
    for m in re.finditer(r'\b(?:struct|class|union)\s+(?:__declspec\([^)]*\)\s*(?:\([^)]*\))?\s*)?(\w+)\s*(?::[^{;]*)?\{',s):
        d=0
        for i in range(m.end()-1,len(s)):
            d+=(s[i]=='{')-(s[i]=='}')
            if d==0: break
        b=s[m.end():i]
        b=re.sub(r'\{[^{}]*\}','',re.sub(r'\{[^{}]*\}','',re.sub(r'\{[^{}]*\}','',b)))
        o.setdefault(m[1],re.sub(r'\s+','',';'.join(sorted(x.strip() for x in b.split(';') if x.strip() and '(' not in x))))
    return o
c=_R+'/work/_near/structs.pkl'
if not os.path.exists(c) or '-r' in sys.argv:
    D=collections.defaultdict(collections.Counter)
    for f in glob.glob(_R+'/queue/matched/*/candidate.cpp')+glob.glob(_R+'/queue/submitted/*/candidate.cpp'):
        for k,v in structs(open(f,errors='replace').read()).items(): D[k][v]+=1
    pickle.dump({k:dict(v) for k,v in D.items()},open(c,'wb'))
D=pickle.load(open(c,'rb'))
for a in sys.argv[1:]:
    if a=='-r': continue
    v,f=a.split(':')
    for k,b in structs(open(_R+'/work/%s/%s.cpp'%(v,f)).read()).items():
        if k in D and b not in D[k]: print(v,f,k,'HERE',b[:110],'| THERE',list(D[k])[0][:110])
