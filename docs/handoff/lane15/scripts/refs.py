# refs.py ADDR... : functions whose code refers to all of these addresses, with state
import where
import pickle,os,sys
D=pickle.load(open(os.path.expanduser('~/idx.pkl'),'rb')); R=where.REPO+'/queue/'
want={int(a,16) for a in sys.argv[1:]}
for v,(t,x) in sorted(D.items()):
    if want<=x:
        st=[q for q in('matched','submitted','claimed','attempted') if os.path.exists(R+q+'/%X'%v)]
        print('%X'%v,len(t),' '.join(st))
