"""batch.py VA[=src] ... : in sevens: claim, put the source in place, compare, submit the EQUAL unit ones, name the rest. src defaults to the released best source"""
import subprocess,sys,json,os,shutil
os.chdir('/home/claude/iblis-2r'); os.environ['IBLIS_CHAT']='2r-l18v'
def sh(*a): r=subprocess.run(a,capture_output=True,text=True); return r.stdout+r.stderr
L=[(x.split('=')+[None])[:2] for x in sys.argv[1:]]
sh('git','pull','-q','--rebase')
while L:
    b,L=L[:7],L[7:]
    b=[x for x in b if not any(os.path.exists(f'queue/{q}/{x[0]}') for q in('matched','submitted')) and not os.path.exists(f'queue/claimed/{x[0]}.json')]
    src={}
    for v,s in b:
        s=s or f'queue/attempted/{v}/best.cpp'; src[v]=open(s,errors='replace').read()
    if not b: continue
    o=sh('python3','tools/claim.py','--va',*[v for v,_ in b])
    mine=[v for v,_ in b if os.path.exists(f'queue/claimed/{v}.json') and '2r-l18v' in open(f'queue/claimed/{v}.json').read()]
    if set(mine)!={v for v,_ in b}: print('not claimed:',set(v for v,_ in b)-set(mine),o.strip().split('\n')[-1][:200])
    ok=[]
    for v in mine:
        os.makedirs(f'work/{v}',exist_ok=True); open(f'work/{v}/candidate.cpp','w').write(src[v]); o=sh('python3','tools/match.py',v)
        try: j=json.load(open(f'work/{v}/last_compare.json'))
        except Exception: j={}
        if j.get('status')=='EQUAL' and j.get('build')=='unit' and 'NOT REVIEWED' not in o: ok.append(v)
        else: print('HOLD',v,o[:400])
    if ok: print(sh('python3','tools/submit.py',*ok).strip().split('\n')[-1])
    print('done',len(ok),ok)
    if len(ok)<len(mine): print('still held:',set(mine)-set(ok)); break
