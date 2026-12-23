import subprocess,concurrent.futures as cf,os,re
os.chdir('/home/claude/r2')
V=[l.split(' ',2) for l in open('/tmp/trial.txt')]; V=[(v,c) for v,c,r in V if 'EQUAL' not in r]
def run(x):
    r=subprocess.run(['python3','tools/match.py',x[0]],capture_output=True,text=True).stdout
    m=re.search(r'.*with (\d+) LTCG dropped.*',r); return x,(m[0].strip()[:240] if m else ('INC '+' '.join(r.split())[:200] if 'INCONS' in r else ''))
with cf.ThreadPoolExecutor(6) as ex:
    for x,r in ex.map(run,V):
        if r: print(x[0],x[1],r,flush=True)
