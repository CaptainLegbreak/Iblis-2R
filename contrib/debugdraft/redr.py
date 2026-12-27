"""redr.py best.json out.jsonl [halt|all] : draft the same pairs again with the present rules"""
import sys,json,os,run
L=json.load(open(sys.argv[1])); out=sys.argv[2]; k=sys.argv[3]; T=int(os.environ.get('T','100'))
had={json.loads(l)['r'] for l in open(out)} if os.path.exists(out) else set(); done=json.load(open('done.json'))
L=[y for y in L if y['r'] not in had and y['r'] not in done and (k=='all' or run.haltin(y['r']))]
L.sort(key=lambda y:y['osize'] if 'osize' in y else 0); print(len(L),flush=True)
run.run([(y['r'],y['d'],T) for y in L],10,int(os.environ.get('JOBS','3')),'rd',log=out); print('end')
