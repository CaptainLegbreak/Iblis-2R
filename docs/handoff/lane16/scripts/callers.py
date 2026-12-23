# callers.py VA...: open / done functions that call each
import json,sys,struct,collections; sys.path.insert(0,'tools')
from workqueue import queue_state
import bisect
st=queue_state(); F=sorted((int(e[0],16),e[1],e[2]) for e in json.load(open('build/functions.json'))['functions'])
d=open('/root/img-filled/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=struct.unpack_from('<H',d,pe+20)[0]
vs,sva,rs,ro=struct.unpack_from('<IIII',d,pe+24+o+8)
import numpy as np
t=np.frombuffer(d,np.uint8,count=rs,offset=ro); idx=np.nonzero((t[:-5]==0xe8)|(t[:-5]==0xe9))[0]
b=np.frombuffer(d[ro:ro+rs],np.uint8); rel=(b[idx+1].astype(np.int64)|b[idx+2].astype(np.int64)<<8|b[idx+3].astype(np.int64)<<16|b[idx+4].astype(np.int64)<<24); rel=np.where(rel>=2**31,rel-2**32,rel); tgt=idx+5+rel
A=[f[0] for f in F]
for a in sys.argv[1:]:
    r=int(a,16)-0x140000000-sva; s=set()
    for i in idx[tgt==r]:
        v=0x140000000+sva+int(i); k=bisect.bisect_right(A,v)-1; s.add(k)
    c=collections.defaultdict(list)
    for k in s: c[st.get('0x%016X'%A[k],('open',))[0] if F[k][2]=='unattributed' else F[k][2]].append(('%X'%A[k],F[k][1]))
    print(a,{x:len(y) for x,y in c.items()}); print('  small open:',sorted([x for q in('open','attempted') for x in c[q]],key=lambda x:x[1])[:40])
