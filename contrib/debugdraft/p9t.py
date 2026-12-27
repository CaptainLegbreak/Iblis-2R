"""p9t.py out.jsonl lo k : draft each function with its likely twins from p9c.json"""
import sys,json,os,run
out,lo,k=sys.argv[1],float(sys.argv[2]),int(sys.argv[3])
c=json.load(open('p9c.json')); b={x['r']:x for x in json.load(open('best.json'))}; done=json.load(open('done.json'))
had={(y['r'],y['d']) for y in map(json.loads,open(out))} if os.path.exists(out) else set()
J=[(x[1],r,x[0]) for r,l in c.items() if r not in done for x in l[:k] if x[1]>=lo and x[1]>=.5*l[0][1] and x[0]!=b.get(r,{}).get('d') and (r,x[0]) not in had]
J.sort(reverse=True); print(len(J),flush=True)
run.run([(r,d,101) for _,r,d in J],12,int(os.environ.get('JOBS','3')),'p9',log=out); print('end')
