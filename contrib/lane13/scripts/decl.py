# decl.py VA... : declarations of the callees in solved sources (by address comment), with counts; and dropped args
import subprocess,sys,re,json,collections
D=json.load(open('/home/claude/iblis-2r/build/ltcg_dropped_args.json'))
def find(o,a):
    if isinstance(o,dict):
        for k,v in o.items():
            if k.upper().endswith(a) or (isinstance(v,dict) and str(v.get('callee','')).upper().endswith(a)): return v
            r=find(v,a)
            if r: return r
    if isinstance(o,list):
        for v in o:
            if isinstance(v,dict) and any(isinstance(x,str) and x.upper().endswith(a) for x in v.values()): return v
            r=find(v,a) if isinstance(v,(dict,list)) else None
            if r: return r
for a in sys.argv[1:]:
    o=subprocess.run("grep -rhE '; *// *0x0*%s' --include=candidate.cpp queue/matched queue/submitted"%a,shell=True,capture_output=True,text=True,cwd='/home/claude/iblis-2r').stdout
    c=collections.Counter(re.sub(r'\s+',' ',l).strip()[:260] for l in o.splitlines())
    print('==',a,'dropped:',str(find(D,a))[:200])
    for l,n in c.most_common(4): print('  ',n,l)
