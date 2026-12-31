# oldback.py : for every submission now waiting, was it sent back before, when, and with which reason
import subprocess,os,json,re
os.chdir('/tmp/boardrepo'); g=lambda *a: subprocess.run(['git']+list(a),capture_output=True,text=True).stdout
now=set(os.listdir('queue/submitted')); out=g('log','--since=2026-12-24','--grep','^verify:','--format=@%h %ad','--date=short','--name-status','--no-renames','--','queue/submitted','queue/matched')
cur=None; D={}; M={}
for l in out.splitlines():
    if l.startswith('@'): cur=l[1:]; continue
    p=l.split('\t')
    if len(p)<2: continue
    q=p[1].split('/')
    if len(q)<4 or q[2] not in now: continue
    (D if q[1]=='submitted' and p[0]=='D' else M if q[1]=='matched' and p[0]=='A' else {}).setdefault(q[2],set()).add(cur)
for v in sorted(D):
    for c in sorted(D[v]-M.get(v,set()),key=lambda x:x.split()[1]):
        h=c.split()[0]; j=g('show','%s:queue/attempted/%s/history.json'%(h,v))
        try: x=json.loads(j)[-1]; r=str(x.get('last_problem') or x.get('reason') or x)[:260]
        except Exception as e: r='no history'
        print(v,c,'|',re.sub(r'\s+',' ',r))
