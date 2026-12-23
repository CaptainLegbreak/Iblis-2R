# dist.py VA [k]: after gx.py run with DIST=1: distinct outputs among the best k scores, with counts and the differing lines
import pickle,sys,glob,difflib,collections
va=sys.argv[1]; k=int(sys.argv[2]) if len(sys.argv)>2 else 4
R=[]
for f in glob.glob('/tmp/gx_%s/u*.pkl'%va): R+=pickle.load(open(f,'rb')); g=pickle.load(open(f[:-4]+'.g','rb'))
C=collections.OrderedDict()
for s,z,n,c in sorted(R,key=lambda r:-r[0]): C.setdefault((s,z,tuple(c)),[]).append(n)
for (s,z,c),ns in list(C.items())[:k]:
    print('==',s,z,len(ns),ns[0][:60])
    for t in list(difflib.unified_diff(list(c),g,lineterm='',n=0))[2:]:
        if not t.startswith('@@'): print('   ',t)
