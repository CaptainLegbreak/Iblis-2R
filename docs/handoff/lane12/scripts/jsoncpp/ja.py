import pickle,sys; sys.path.insert(0,'/root'); 
from bt import w,F
st=w.queue_state(); mn=float(sys.argv[1])
for r in sorted(pickle.load(open('/root/x/ft/json0.5.0.res','rb')),key=lambda r:r[0]):
    s=st.get(r[0],('open',))[0]
    if r[7]>12 and (r[3]>=mn) and (s not in('matched','submitted') or len(sys.argv)>2): print(r[0][9:],r[1],r[6],s,r[3],r[4][5:],r[5][:70])
