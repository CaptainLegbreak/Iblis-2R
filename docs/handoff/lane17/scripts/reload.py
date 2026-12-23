"""functions (matched and open) that load [reg] type, test a state bit at +0xb30.., then load [reg] again with no call/store between"""
import sys,os,re;sys.path[:0]=['/home/user/s','/home/claude/iblis-2r/tools'];os.chdir('/home/claude/iblis-2r')
import fam
from common import functions
for k,f in functions().items():
    va=int(k,16); n='%X'%va
    if f['size']>4000 or f['size']<60: continue
    L=fam.dis(va,f['size'])
    if not any('0xb30' in x for x in L): continue
    st='m' if any(os.path.exists('queue/%s/%s'%(q,n)) for q in('matched','submitted')) else 'a' if os.path.exists('queue/attempted/'+n) else '-'
    last={}
    for i,x in enumerate(L):
        if x.startswith('call'): last={}
        m=re.match(r'mov \w+, (?:dword ptr |d )?\[(\w+)\]$',x)
        if m and not re.search('qword|q \[',x):
            r=m.group(1)
            if r in last and any('0xb' in y for y in L[last[r]:i]) and not any(re.match(r'(mov|lea|add) %s,'%r,y) for y in L[last[r]:i]): print(st,n,f['size'],'%d->%d'%(last[r],i))
            last[r]=i
