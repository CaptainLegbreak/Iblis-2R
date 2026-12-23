import sys,json,subprocess,os,multiprocessing as mp,re
R='/home/claude/r2'
def w(x):
    d,s,v,_=x
    try: r=subprocess.run(['python3','tools/match.py',v,'--scratch','--src',f'{R}/queue/attempted/{v}/best.cpp'],cwd=R,capture_output=True,text=True,timeout=120); o=r.stdout+r.stderr
    except Exception as e: o=repr(e)
    return v,s,d,o
if __name__=='__main__':
    L=[x for x in json.load(open('/tmp/dropl.json')) if 100<x[0]<=int(sys.argv[1])]
    with mp.Pool(4) as p, open('/tmp/dropres.jsonl','a') as f:
        for r in p.imap_unordered(w,L): f.write(json.dumps(r)+'\n'); f.flush()
