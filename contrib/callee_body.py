#!/usr/bin/env python3
"""callee_body.py TARGET CALLEE [target source] -> work/TARGET/candidate.cpp with the matched callee's body in an unnamed namespace (noinline), as the link knew it"""
import re,sys,os
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))+"/"
T,C=sys.argv[1:3]
def rd(v):
    for d in ('submitted','matched','attempted'):
        for n in ('candidate.cpp','best.cpp'):
            p=R+'queue/%s/%s/%s'%(d,v,n)
            if os.path.exists(p): return open(p).read(),d
t=(open(sys.argv[3]).read() if len(sys.argv)>3 else rd(T)[0]); c,d=rd(C); print('callee from',d)
t=t.replace('1400784A0','14006E660'); t=re.sub(r'virtual void\* (GetDeleter|Slot0)\(\);(\s+// 0x0000000140078600)',r'virtual void* void_vtable();\2',t)
c=re.sub(r'^// iblis: std:.*\n','',c,flags=re.M)
mk=re.search(r'^// 0x0*%s.*\n(?:// .*\n)*((\w+)::\2\()'%C,c,re.M)
cls=mk[2]
# the class block
i=re.search(r'^(struct|class)[^\n;]*\b%s\b[^\n;]*\n\{'%cls,c,re.M).start(); j=c.index('\n};\n',i)+4
block=c[i:j]
block2=re.sub(r'^(\s+)(?:__declspec\(noinline\) )?(%s\([^;{]*\);)'%cls,r'\1__declspec(noinline) \2',block,flags=re.M)
print('noinline' , block!=block2)
body=c[mk.start():]
pre=c[:i]+'// The callee, whose body the link knew here.\nnamespace\n{\n'+block2+'}\n'+c[j:mk.start()]+body
# in the target: service struct declared with the marker
m=re.search(r'^\s+(\w+)\([^;{]*\);\s+// 0x0*%s'%C,t,re.M)
svc=m[1]; a=re.search(r'^(struct|class)[^\n;]*\b%s\b[^\n;]*\n\{'%svc,t,re.M).start(); b=t.index('\n};\n',a)+4
print('service',svc,'->',cls); print(t[a:b])
t=t[:a]+t[b:]
t=re.sub(r'\b%s\b'%svc,cls,t)
t=re.sub(r'^(struct|class) %s;.*\n'%cls,'',t,flags=re.M)
# names both define: keep the callee's
names=lambda s:set(re.findall(r'^(?:struct|class|union)(?: __declspec\(\w+\))? (\w+)[^;\n]*\n\{',s,re.M))|set(re.findall(r'^(?:struct|class|union) (\w+)[^;\n]*\{.*\};',s,re.M))
for n in names(pre)&names(t):
    a=re.search(r'^(struct|class|union)[^\n;]*\b%s\b[^\n;]*\n?\{'%n,t,re.M).start(); 
    l=t.index('\n',a); b=l+1 if '};' in t[a:l] else t.index('\n};\n',a)+4
    t=t[:a]+t[b:]; print('dropped the target\'s',n)
have=set(l.strip() for l in t.split('\n') if l.strip().startswith(('extern','inline void*','#')))
if '#include "D2R/Allocator.h"' in t or 'operator new' in t:
    pre=re.sub(r'^inline void\* (__cdecl )?operator new\(.*\n','',pre,flags=re.M)
hp=set(l.strip() for l in pre.split('\n') if l.strip().startswith('extern'))
t='\n'.join(l for l in t.split('\n') if not(l.strip() and l.strip() in hp))
pre='\n'.join(l for l in pre.split('\n') if not(l.strip() and l.strip() in have and not l.startswith('extern')))
heads=[l for l in t.split('\n') if l.startswith(('// iblis: std','#include','#pragma'))or l.startswith('extern "C" long _Inter')]
t='\n'.join(l for l in t.split('\n') if l not in heads)
# only one title comment line
out='\n'.join(heads)+'\n'+pre+'\n'+t
if 'iblis: std' in out:
    l=[x for x in out.split('\n') if x.startswith('// iblis: std')][0]
    out=l+'\n'+'\n'.join(x for x in out.split('\n') if not x.startswith('// iblis: std'))
os.makedirs(R+'work/'+T,exist_ok=True)
open(R+'work/%s/candidate.cpp'%T,'w').write(out)
