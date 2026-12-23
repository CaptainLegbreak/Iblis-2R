"""r2try.py VA files... : match.py in the trial copy (trial args table), one line per file; r2try.py +CALLEE:arg ... adds entries"""
import sys,subprocess,os,shutil,re,json
os.chdir('/home/claude/r2'); a=sys.argv[1:]
add=[x for x in a if x[0]=='+']; a=[x for x in a if x[0]!='+']
if add:
    T=json.load(open('build/ltcg_dropped_args.json')); C=T['callees']
    for x in add:
        t,p=x[1:].split(':'); e=C.setdefault('0x%016X'%int(t,16),{'dropped':[],'sites':1,'set_counts':[0,0,0,0]}); e['dropped']=sorted(set(e['dropped']+[int(p)]))
    json.dump(T,open('build/ltcg_dropped_args.json','w'),indent=1)
if a:
    v=a[0]; os.makedirs('work/'+v,exist_ok=True)
    for f in a[1:]:
        shutil.copy('/home/claude/iblis-2r/work/'+v+'/'+f,f'work/{v}/candidate.cpp')
        r=subprocess.run(['python3','tools/match.py',v],capture_output=True,text=True).stdout.strip()
        m=re.search(r'LTCG dropped.*',r); b=r.splitlines()
        print(f,b[0] if b else '?', (m[0] if m and 'DIFF' in r else ' '.join(x.strip() for x in b[1:4]) if 'EQUAL' not in r else '')[:230],flush=True)
