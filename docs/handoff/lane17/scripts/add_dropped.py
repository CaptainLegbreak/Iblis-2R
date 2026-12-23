"""add_dropped.py <repo> <entries.json>: insert reviewed entries at the end of build/ltcg_dropped_args.json (no re-sort).
entries.json: {"0x140B2CA70": {"dropped":[2],"sites":13,"evidence":"..."}, ...}; merges into an existing entry."""
import json,sys
p=sys.argv[1]+'/build/ltcg_dropped_args.json'
raw=open(p,newline='').read(); d=json.loads(raw)
assert json.dumps(d,indent=1,ensure_ascii='\\u' in raw)+'\n'==raw or json.dumps(d,indent=1,ensure_ascii=False)+'\n'==raw, 'round trip differs'
ea = json.dumps(d,indent=1)+'\n'==raw
for k,v in json.load(open(sys.argv[2])).items():
    k='0x%016X'%int(k,16); c=d['callees']
    if k in c:
        c[k]['dropped']=sorted(set(c[k]['dropped'])|set(v['dropped'])); c[k]['evidence']=c[k].get('evidence','')+('; ' if c[k].get('evidence') else '')+v['evidence']; c[k]['manual']=True
        print('merged',k)
    else: c[k]={'name':'','dropped':v['dropped'],'sites':v['sites'],'manual':True,'evidence':v['evidence']}; print('added',k)
open(p,'w',newline='').write(json.dumps(d,indent=1,ensure_ascii=ea)+'\n')
