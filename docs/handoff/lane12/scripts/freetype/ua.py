import json,sys
sys.path.insert(0,'/root/ftdl'); sys.path.insert(0,'/root'); import plan
p=json.load(open('build/ltcg_proved_args.json'))['callees']; d=json.load(open('build/ltcg_dropped_args.json')); d=d.get('callees',d)
R={int(k,16):v for k,v in p.items()}; T2={int(k,16) for k in d if k.startswith('0x')}
print({'%X'%k:(v,k in T2) for k,v in R.items() if 0x1409D4000<=k<0x140A14500})
for v in sys.argv[1:]:
    T=sorted(set(plan.targets(v))); print(v,[('%X'%t,R.get(t),'T' if t in T2 else '') for t in T if t in R or t in T2])
