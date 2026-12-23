# bulk.py PKL MIN [MAXN] : nport+scratch match every candidate against its best twins, in parallel
import sys,os,pickle,subprocess,json,time
from concurrent.futures import ThreadPoolExecutor
os.chdir('/home/claude/iblis-2r'); env=dict(os.environ,IBLIS_CHAT='2r-l14a'); env.pop('TMPDIR',None)
L=[o for o in pickle.load(open(sys.argv[1],'rb')) if o[0]>=float(sys.argv[2])]
out=open('/home/claude/bulk2.jsonl','a'); T0=time.time(); LIM=float(os.environ.get('LIM','55'))
done={json.loads(l)['va'] for l in open('/home/claude/bulk2.jsonl')}
def one(o):
    v='%X'%o[1]; best=None
    if v in done or time.time()-T0>LIM: return
    for r,tw in o[3][:2]:
        if r<o[0]-.08: break
        p=subprocess.run(['python3','/home/claude/s/nport.py',v,tw],capture_output=True,text=True,env=env)
        if p.returncode: res=('PORTERR',p.stderr[-120:],999)
        else:
            m=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch'],capture_output=True,text=True,env=env).stdout.split('\n')[1:4]
            st=m[0].split()[-1] if m[0] else '?'
            d=subprocess.run(['python3','/home/claude/s/dd.py',v,'0'],capture_output=True,text=True).stdout.split('\n'); n=sum(l.startswith('*') for l in d) if len(d)>2 else (0 if st=='EQUAL' or st.startswith('INC') else 998)
            res=(st,(m[1] if len(m)>1 else '')[:150],n)
        if best is None or res[2]<best[1][2] or res[0]=='EQUAL':
            best=(tw,res); os.path.exists('work/%s/candidate.cpp'%v) and open('work/%s/ported.cpp'%v,'w').write(open('work/%s/candidate.cpp'%v).read())
        if res[0] in('EQUAL','INCONSISTENT'): break
    if best is None: return
    out.write(json.dumps(dict(va=v,size=o[2],sim=round(o[0],2),tries=o[4],twin=best[0],st=best[1][0],n=best[1][2],why=best[1][1]))+'\n'); out.flush()
with ThreadPoolExecutor(5) as ex: list(ex.map(one,L))
print('done' if time.time()-T0<LIM else 'more')
