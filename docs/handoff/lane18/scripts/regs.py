import os,re,json,sys
sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from common import *; from workqueue import *
st=queue_state(); fn=functions(); R=[]
for v in os.listdir('queue/attempted'):
    if v.startswith('.'): continue
    if int(v,16)<0x141000000 or int(v,16)>=0x141540000: continue
    k=va_key('0x'+v)
    if st.get(k,('',))[0] in('submitted','matched','claimed') or fn[k]['state'] in NOT_TARGETS: continue
    h=json.load(open(f'queue/attempted/{v}/history.json')); t=' '.join(x.get('reason','') or '' for x in h)
    n=f'queue/attempted/{v}/NOTES.md'; t+=open(n,errors='replace').read() if os.path.exists(n) else ''
    m=re.search(r'\br(8|9|10|11)d?\b[^.]{0,60}(across|live|kept|keeps|preserv|surviv)|(across|preserv|keeps)[^.]{0,60}\br(8|9|10|11)d?\b|volatile register|IPRA',t)
    if m:
        ds=[x['distance'] for x in h if x.get('distance') is not None]
        R.append((min(ds) if ds else 9999,v,fn[k]['size'],len(h),'noinline' in t,t[max(0,m.start()-60):m.end()+90].replace('\n',' ')))
R.sort(); print(len(R))
for r in R[:int(sys.argv[1])]: print(*r)
