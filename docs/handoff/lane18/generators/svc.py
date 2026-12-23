"""svc.py VA ... : source for a Battle.net service registration (model 0x141271850) from the code"""
import re,sys,subprocess
sys.path.insert(0,'/home/claude/iblis-2r/tools')
import os; os.chdir('/home/claude/iblis-2r')
from common import *
from atom import w
exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
def cstr(a):
    b=image_bytes(a) if 'image_bytes' in globals() else None
    return b
M=open('queue/matched/141271850/candidate.cpp').read()
def dis_(v):
    o=subprocess.run(['bash','/home/claude/scripts/k.sh',v],capture_output=True,text=True).stdout
    L=[]
    for l in o.split('\n'):
        if l.startswith('- ') or l.startswith('=='): continue
        for x in l.split('|'):
            x=x.strip()
            m=re.match(r'([0-9a-f]{3,4}) (.*)',x)
            if m: L.append(m[2].strip())
    S=dict(re.findall(r"^- ([0-9A-F]+) data .*?b'(.*)'",o,re.M))
    return L,S,o
def gen(v,strings):
    L,S,o=dis_(v)
    i=next(k for k,x in enumerate(L) if x.startswith('movzx eax, b['))
    name=re.search(r'\[([0-9A-F]+)\]',L[i])[1]
    n=int(next(re.search(r'r8d, (0x[0-9a-f]+|\d+)',x)[1] for x in L[i:] if x.startswith('and r8d')),0)
    h=int(next(re.search(r', (0x[0-9a-f]+)',x)[1] for x in L[i:] if re.match(r'mov d\[r\w\w \- \w+\], 0x[0-9a-f]{5,}',x)),0)
    calls=[k for k,x in enumerate(L) if x=='call 14005CDA0']
    meth=[]
    for c in calls:
        ln=S_=None
        for x in L[c-4:c]:
            m=re.match(r'mov r8d, (\w+)',x); ln=int(m[1],0) if m else ln
            m=re.match(r'lea r8d, .*',x)
            m=re.match(r'lea rdx, \[([0-9A-F]{9})\]',x); S_=m[1] if m else S_
        idn=opt=key=None
        for x in L[c:c+9]:
            m=re.match(r'movabs rax, (\w+)',x); idn=int(m[1],0) if m else idn
            m=re.match(r'mov d\[(.*?)\], (\w+)',x)
            if m:
                if opt is None: opt=m[2]
                else: key=m[2]
        meth.append((ln,S_,idn,opt,key))
    return name,n,h,meth,L
if __name__=='__main__':
    for v in sys.argv[1:]:
        r=gen(v,{}); print(v,r[:4]); print([x for x in r[4] if 'call q[rax' in x][-2:])
