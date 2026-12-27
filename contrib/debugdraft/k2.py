"""k2.py out.jsonl lo: every draft over lo drafted again with the known bodies of all its small callees"""
import sys,json,run,known,os
b={y['r']:y for y in json.load(open('best.json'))}; done=json.load(open('done.json')); lo=float(sys.argv[2])
had={(y['r'],y['T']) for y in map(json.loads,open(sys.argv[1]))} if os.path.exists(sys.argv[1]) else set()
J=[]
for r,y in sorted(b.items(),key=lambda z:-z[1]['ratio']):
    T=y['T']%10000; T=T if T in(100,101,40,400) else 100
    if r in done or y['ratio']<lo or (r,160000+T) in had: continue
    if known.callees(r): J.append((r,y['d'],160000+T))
print(len(J),flush=True); os.environ['WC']=os.getcwd()+'/w/k2'; run.run(J,8,int(os.environ.get('JOBS','3')),'k2',log=sys.argv[1]); print('end')
