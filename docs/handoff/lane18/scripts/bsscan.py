import sys,re,os
sys.path.insert(0,'/home/claude/iblis-2r/contrib/families/near'); sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from mf import lst,dis,F
from img import rd
Q={q:set(os.listdir('queue/'+q)) for q in('submitted','matched','attempted')}
seen=set(open('/root/s/bsopen.txt').read().split())
out=[]
for v in F:
    n='%X'%v
    if n in Q['submitted'] or n in Q['matched'] or not 16<F[v]<6000 or n in seen: continue
    b=rd(v,F[v])
    if b is None: continue
    if (re.search(rb'\x03[\x40-\x7f\x24]?.?\x10.{0,14}\x89.{1,2}\x34',b,re.S) and b.count(b'\x34')>0): out.append((n,'lite',F[v],n in Q['attempted']))
    elif re.search(rb'\xe8....\x03.{1,30}\x89.{1,2}[\x14\x18\x1c]',b[-80:],re.S) and b'\x80\x00\x00\x00' in b: out.append((n,'full',F[v],n in Q['attempted']))
print(len(out))
for x in out: print(*x)
