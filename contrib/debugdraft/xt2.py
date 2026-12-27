"""xt2.py out.jsonl : second settings, only where they can change something: small budget (20100) when the full draft inlined a lot, without p6 (10100/10101) when p6 was used, 400"""
import sys,json,os,run
out=sys.argv[1]; p6=json.load(open('p6.json')); D={}
for l in open('a7.jsonl'):
    y=json.loads(l); D[y['r'],y['T']]=y
o={r[0] for r in json.load(open('../open.json'))}; done=json.load(open('done.json')); had={(y['r'],y['T']) for y in map(json.loads,open(out))} if os.path.exists(out) else set(); J=[]
for (r,T),y in D.items():
    if r not in o or r in done or (y.get('ratio') or 0)>=.995 or T!=100: continue
    z=D.get((r,101),{}); f=y.get('fail') or []; Ts=[]
    if (y.get('inl') or 0)>10 or any(x[1]=='budget' for x in f) or 'ratio' not in y: Ts.append(20100)
    b=set(y.get('bind') or {})|set(z.get('bind') or {})
    if b&set(p6): Ts+=[10100,10101]
    J+=[(r,y['d'],t,y.get('osize',9999)) for t in Ts if (r,t) not in had]
J.sort(key=lambda x:x[3]); J=[x[:3] for x in J]; print(len(J),flush=True)
run.run(J,12,int(os.environ.get('JOBS','3')),'x2',log=out); print('end')
