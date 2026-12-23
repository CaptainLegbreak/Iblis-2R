import sys,re,os,json; sys.path.insert(0,'tools'); import common
from workqueue import *
F=common.functions(); st=queue_state()
off=lambda a:0x1407E2E00<=a<0x140820000 or 0x140EB0000<=a<0x1410F0000 or a>=0x141540000
for l in open('/mnt/project-files/d2r/lane14/clusters.txt'):
    m=re.match(r'(\d+) (\d+) (\d+) : (.*)',l)
    if not m or int(m[1])%9!=8 or int(m[1]) in (8,12,24,27,31,45,54): continue
    o=[]
    for x in m[4].split():
        v,s=x.split('/'); k='0x%016X'%int(v,16)
        if off(int(v,16)) or F[k]['state'] in ('middleware','protected','missing') : continue
        q=st.get(k,('',))[0]
        if q in('submitted','matched','claimed'): continue
        d='-'
        h='queue/attempted/%s/history.json'%v
        if os.path.exists(h):
            ds=[y['distance'] for y in json.load(open(h)) if y.get('distance') is not None]; d=min(ds) if ds else 'n'
        o.append((v,int(s),d))
    if o: print(m[1],len(o),sum(a[1] for a in o),' '.join('%s/%d/%s'%a for a in o))
