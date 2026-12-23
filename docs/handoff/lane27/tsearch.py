"""tsearch.py VA FILE N [seed] : from one near source, many random stacks of 1 to 4 harmless edits; prints the first ones that score 0"""
import sys,random,time; sys.path[:0]=['/home/claude/scripts','/root/s/perm']
from combo import *
import mut
OK='temp inline_var split_decl paramref decls commute loopform incform compound scope swap_stmt ternary_if if_ternary early_ret ret_nest andsplit initlist if_flip move_stmt'.split()
for k in list(mut.MU):
    if k not in OK: del mut.MU[k]
va,f,n=sys.argv[1],sys.argv[2],int(sys.argv[3]); random.seed(int(sys.argv[4]) if len(sys.argv)>4 else 0)
c=open(f).read(); t0=time.time(); seen={c}; best=ev(va,[c],1)[0]; pool=[(best,c,[])]
while n>0 and time.time()-t0<float(__import__('os').environ.get('SECS','100')):
    T=[];H=[]
    while len(T)<192:
        s,t,h=random.choice(pool); m=mut.mutate(t,False,random.choice((1,1,2,2,3)))
        if m and m[0] not in seen and len(h)<6: seen.add(m[0]); T.append(m[0]); H.append(h+m[1])
    S=ev(va,T,4,16); n-=len(T)
    z=[(s,h,t) for s,h,t in zip(S,H,T) if s<=0.01]
    if z:
        z.sort(key=lambda x:len(x[1])); print('ZERO',va,z[0][1]); open(W+va+'/ts.cpp','w').write(z[0][2]) if 0 else open(f'/home/claude/iblis-2r/work/{va}/ts.cpp','w').write(z[0][2]); break
    pool+=[(s,t,h) for s,h,t in zip(S,H,T) if s<=pool[0][0]+0.01]; b=min(x[0] for x in pool); pool=[x for x in pool if x[0]<=b+0.01][:400]
b=min(pool,key=lambda x:(x[0],len(x[2]))); open(f'/home/claude/iblis-2r/work/{va}/tsbest%s.cpp'%(sys.argv[4] if len(sys.argv)>4 else ''),'w').write(b[1]); print(b[2])
print(va,'best',min(x[0] for x in pool),'pool',len(pool),round(time.time()-t0,1))
