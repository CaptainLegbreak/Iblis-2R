"""xt.py out.jsonl T,T,.. [margin] : more draft settings for the functions whose newest drafts are worse than an older one"""
import sys,json,os,run
out=sys.argv[1]; Ts=[int(x) for x in sys.argv[2].split(',')]; mg=float(sys.argv[3]) if len(sys.argv)>3 else .01
old={y['r']:y for y in json.load(open('best.old.json'))}; n={}
for l in open('a7.jsonl'):
    y=json.loads(l)
    if 'ratio' in y and y['ratio']>n.get(y['r'],{}).get('ratio',-1): n[y['r']]=y
o={r[0] for r in json.load(open('../open.json'))}; done=json.load(open('done.json'))
L=[y for r,y in n.items() if r in old and r in o and r not in done and y['ratio']<old[r]['ratio']-mg and y['osize']<int(os.environ.get('MX','600'))]
J=[(y['r'],y['d'],T) for y in L for T in Ts]; print(len(J),flush=True)
run.run(J,12,int(os.environ.get('JOBS','3')),'xt',log=out); print('end')
