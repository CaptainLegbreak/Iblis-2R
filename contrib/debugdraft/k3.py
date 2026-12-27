"""k3.py out.jsonl lo: redraft the functions whose twin hands over a function's address"""
import sys,json,run,known,os
b={y['r']:y for y in json.load(open('best.json'))}; done=json.load(open('done.json')); lo=float(sys.argv[2]); A=json.load(open('adr3.json'))
A=set(A) 
had={(y['r'],y['T']) for y in map(json.loads,open(sys.argv[1]))} if os.path.exists(sys.argv[1]) else set()
J=[]
for r,y in sorted(b.items(),key=lambda z:-z[1]['ratio']):
    if r in done or r not in A or y['ratio']<lo: continue
    T=y['T']%10000; T=T if T in(100,101,40,400) else 100
    for q in {T}|({160000+T} if known.callees(r) else set()):
        if (r,q) not in had: J.append((r,y['d'],q))
print(len(J),flush=True); os.environ['WC']=os.getcwd()+'/w/k3'; run.run(J,8,int(os.environ.get('JOBS','3')),'k3',log=sys.argv[1]); print('end')
