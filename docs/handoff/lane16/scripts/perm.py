# perm.py VA gen.py [callee "[4,5]"]... : gen() yields (label, source); runs in 4 private work folders, prints the best few
import sys,os,re,subprocess,json,importlib.util,shutil
from concurrent.futures import ThreadPoolExecutor
import queue as Q
sys.path.insert(0,'/root/scripts'); import objcmp
va=sys.argv[1]; spec=importlib.util.spec_from_file_location('g',sys.argv[2]); g=importlib.util.module_from_spec(spec); spec.loader.exec_module(g)
env=dict(os.environ); env.pop('TMPDIR',None); drops=sys.argv[3:]
src='/home/claude/iblis-2r/build/ltcg_dropped_args.json'
q=Q.Queue(); IMG=objcmp.img(va)
for i in range(1,5):
    d=json.load(open(src))
    for k in range(0,len(drops),2):
        e=d['callees'].setdefault('0x%016X'%int(drops[k],16),{'name':'','dropped':[],'sites':0,'set_counts':[]}); e['dropped']=sorted(set(e['dropped'])|set(json.loads(drops[k+1])))
    json.dump(d,open('/root/w%d/build/ltcg_dropped_args.json'%i,'w'),indent=1)
    os.makedirs('/root/w%d/work/%s'%(i,va),exist_ok=True); q.put(i)
os.makedirs('/tmp/perm/'+va,exist_ok=True)
def run(t):
    lab,s=t; i=q.get()
    try:
        w='/root/w%d/'%i; open(w+'work/%s/candidate.cpp'%va,'w').write(s)
        o=subprocess.run(['python3','tools/match.py','0x'+va,'--scratch'],cwd=w,env=env,capture_output=True,text=True); o=o.stdout+o.stderr
        ls=[l.strip() for l in o.split('\n') if ('ours' in l or 'rror' in l or 'EQUAL' in l or 'uses 0x' in l or 'INCONS' in l)]
        m=re.findall(r'(\d+) byte\(s\) differ',o); z=re.findall(r'ours is (\d+) bytes, the original is (\d+)',o)
        last=ls[-1] if ls else o[-200:]
        k=0 if re.search(r'^\s*(EQUAL|INCONSISTENT)',o,re.M) else int(re.findall(r'(\d+) byte\(s\) differ',last)[0]) if 'byte(s) differ' in last else 1000+abs(int(z[-1][0])-int(z[-1][1])) if z else 5000
        open('/tmp/perm/%s/%s.cpp'%(va,re.sub(r'\W+','_',str(lab))),'w').write(s)
        if k:
            try: k2=objcmp.dist(va,w+'work/%s/candidate.obj'%va,IMG)
            except Exception as ex: k2=9999
            k=(k2,k)
        else: k=(0,0)
        return k,str(lab),last[:190]
    finally: q.put(i)
items=list(g.gen())
with ThreadPoolExecutor(4) as ex: res=sorted(ex.map(run,items),key=lambda x:x[0])
print(len(res),'tried'); n=int(os.environ.get('N','6'))
for r in res[:n]: print(*r)
