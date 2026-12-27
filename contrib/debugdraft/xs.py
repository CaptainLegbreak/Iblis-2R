"""xs.py out.jsonl regex [n] : redraft functions whose current best source matches regex, at the best T; compares with best.json"""
import sys,json,os,re,run
out,rx=sys.argv[1:3]; n=int(sys.argv[3]) if len(sys.argv)>3 else 10**9
b=json.load(open('best.json')); b=b if isinstance(b,list) else list(b.values()); done=json.load(open('done.json')); o={r[0] for r in json.load(open('../open.json'))}
had={(y['r'],y['T']) for y in map(json.loads,open(out))} if os.path.exists(out) else set()
L=[]
for y in sorted(b,key=lambda y:y['osize']):
    if y['r'] not in o or y['r'] in done or 'ratio' not in y or y['ratio']>=1: continue
    p=y.get('path') or f"w/c/{y['r']}_{y['T']}.cpp"
    if os.path.exists(p) and re.search(rx,open(p).read()): L.append(y)
if n<len(L): L=L[::len(L)//n]
J=[(y['r'],y['d'],y['T']) for y in L if (y['r'],y['T']) not in had]; print(len(L),len(J),flush=True)
if os.environ.get('KEEP')=='1':
    import shutil; os.makedirs('w/c6',exist_ok=True)
    for r,d,T in J:
        s=f'w/c/{r}_{T}.cpp'
        if os.path.exists(s): shutil.copy(s,'w/c6/')
run.run(J,12,int(os.environ.get('JOBS','3')),'xs',log=out)
R={(y['r'],y['T']):y for y in map(json.loads,open(out))}; d=[]
for y in L:
    z=R.get((y['r'],y['T']))
    if z: d.append(((z.get('ratio') or 0)-y['ratio'],y['r'],y['T'],y['ratio'],z.get('ratio'),str(z.get('err') or '')[:80]))
d.sort(); print('mean',sum(x[0] for x in d)/max(1,len(d)),'up',sum(x[0]>.003 for x in d),'down',sum(x[0]<-.003 for x in d),len(d)); print(*d[:12],'',*d[-12:],sep='\n')
