# calls.py name src : the calls of ours and of the image, in address order, aligned
import sys,subprocess,re,difflib; from clib import *
n,src=sys.argv[1:3]; print(score(n,open(src).read(),'cs')); s='/tmp/cl/%X.cs'%G.FN[n]; f=[a for a,v in markers(s+'.cpp')[0].items() if v==G.FN[n]][0]
o=Obj(s+'.obj'); q=[x for x in o.functions() if x['name']==f][0]; mk_=markers(s+'.cpp')[0]
A=[]
for off,idx,kind in o.sections[q['sec']-1]['relocs']:
    if kind.startswith('REL32') and bytes(o.sections[q['sec']-1]['data'][off-1:off])==b'\xe8':
        nm=o.symbols[idx]['name']; A.append((off-1-q['value'],'%X'%mk_[nm] if nm in mk_ else nm))
R=[]
for l in subprocess.run(['python3','/root/s/an.py','%X'%G.FN[n]],capture_output=True,text=True,cwd='/home/claude/iblis-2r').stdout.splitlines():
    m=re.match(r'(\w+) call 0x(\w+)',l)
    if m: R.append((m[1],m[2].upper()))
N={'%X'%v:k for k,v in G.FN.items()}
sm=difflib.SequenceMatcher(None,[a[1][-9:] for a in A],[r[1][-9:] for r in R],autojunk=False)
for t,i,j,k,l in sm.get_opcodes():
    if t!='equal': print(t,'ours',[('%x'%a,N.get(b,b)) for a,b in A[i:j]],'orig',[(a,N.get(b,b)) for a,b in R[k:l]])
