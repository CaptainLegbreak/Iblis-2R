# en.py: every combination of alternatives in a vector spec, scored by qz.  use: en(v,E,src,alts,Ps=[...],**k); src holds @0@,@1@..
import itertools,subprocess,sys
exec(open('/home/claude/s/vx.py').read())
POST={}
def en(v,E,src,alts,Ps=('nnn',),n=6,**k):
    global put
    L=[];X=[]; keep=put; put=lambda v_,t_:t_
    F=pool if k.pop('entt',0) else eback if k.pop('eb',0) else grow
    for c in itertools.product(*[range(len(a)) for a in alts]):
        s=src
        for i,j in enumerate(c): s=s.replace(f'@{i}@',alts[i][j])
        for P in Ps:
            L.append(' '.join(map(str,c))+' '+P); y=F(v,E,s,P=P,**k)
            for i,j in enumerate(c): y=y.replace(f'@{i}@',alts[i][j])
            for o_,n_ in POST.get(v,[]): y=(y.replace(o_,n_,1) if o_ in y else y+'// POSTMISS')
            X.append(y)
    put=keep; f=f'/home/claude/s/en_{v}.py'; open(f,'w').write('LAB=%r\nTEXTS=%r\n'%(L,X))
    r=subprocess.run(['qz',v,f,str(n)],capture_output=True,text=True).stdout; print(len(L),v); print('\n'.join(x[:150] for x in r.strip().split('\n')))
