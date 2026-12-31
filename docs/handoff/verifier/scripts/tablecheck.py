# tablecheck.py ROOT ARGLIST OUT : list every recorded function that calls a callee of ARGLIST (VA:idx words), and the callees themselves, as runlist.py input. Run it before adding entries: an entry can break a recorded caller whose source leaves the argument out.
import pickle,os,sys
root,L,out=sys.argv[1:4]; C,P=pickle.load(open('/home/claude/refs.pkl','rb')); R=root+'/queue/matched'; T=set()
for x in open(L).read().split():
    v=int(x.split(':')[0],16); T|={'%X'%c[0] for c in C.get(v,[])}|{'%X'%v}
T=[v for v in sorted(T) if os.path.exists('%s/%s/candidate.cpp'%(R,v))]; open(out,'w').write('\n'.join('0x0000000%s\t%s/%s/candidate.cpp'%(v,R,v) for v in T)); print(len(T),'recorded callers and callees')
