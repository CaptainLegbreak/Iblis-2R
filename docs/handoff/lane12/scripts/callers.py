import json,sys,collections,re
sys.path.insert(0,'/root'); from sd import *
G=json.load(open('/home/claude/iblis-2r/build/callgraph.json'))['callees']
T={'0x0000000'+x.upper().replace('0X','') if len(x)<12 else x for x in sys.argv[1:]}
O={x[0]:x for x in json.load(open('/root/open.json'))}; st=w.queue_state()
R=[v for v,c in G.items() if v in O and st.get(v,('open',))[0] not in('matched','submitted','claimed') and T&set(c)]
g=collections.defaultdict(list)
for v in R: g[O[v][1]].append(v)
for s,vs in sorted(g.items(),key=lambda x:-len(x[1])*x[0]): print(s,len(vs),[v[9:] for v in vs[:6]],[O[v][2:4] for v in vs[:3]])
