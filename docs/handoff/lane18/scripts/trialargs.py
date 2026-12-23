"""trialargs.py /tmp/any.txt : adds those entries to the trial copy's table and runs match.py there for each function"""
import json,ast,sys,subprocess,os,shutil,concurrent.futures as cf
os.chdir('/home/claude/r2'); T=json.load(open('build/ltcg_dropped_args.json')); C=T['callees']; vs=[]
for l in open(sys.argv[1]):
    v,s,c,r=l.split(' ',3); vs.append((v,int(c)))
    for t,p in ast.literal_eval(r):
        k='0x%016X'%int(t,16); e=C.setdefault(k,{'dropped':[],'sites':1,'set_counts':[0,0,0,0]}); 
        if p not in e['dropped']: e['dropped']=sorted(e['dropped']+[p])
json.dump(T,open('build/ltcg_dropped_args.json','w'),indent=1)
def run(x):
    v,c=x; os.makedirs(f'work/{v}',exist_ok=True); shutil.copy(f'queue/attempted/{v}/best.cpp',f'work/{v}/candidate.cpp')
    try: r=subprocess.run(['python3','tools/match.py',v],capture_output=True,text=True,timeout=100).stdout
    except Exception as e: return v,c,'ERR'
    return v,c,('EQUAL ' if 'EQUAL' in r else '')+(r.strip().splitlines() or ['?'])[0][:150]
with cf.ThreadPoolExecutor(6) as ex:
    for f in cf.as_completed([ex.submit(run,x) for x in vs]): print(*f.result(),flush=True)
