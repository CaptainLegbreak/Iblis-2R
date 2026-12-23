# var.py VA variants.py : variants is list of lists of (old,new); base = candidate.cpp saved
import sys,subprocess,os,re
os.environ['IBLIS_CHAT']='2r-l12x'; os.environ.pop('TMPDIR',None)
R=os.environ.get('MR','/home/claude/iblis-2r')
def run(va,src):
    p=f'{R}/work/{va}/candidate.cpp'; open(p,'w').write(src)
    r=subprocess.run(['python3','tools/match.py','0x'+va,'--scratch'],cwd=R,capture_output=True,text=True)
    o=[l for l in (r.stdout+r.stderr).split('\n') if 'bodies not' not in l and l.strip()]
    import re
    return [re.sub(r'with the PGO layout .*?\)\): ','PGO: ',x) for x in (o[1:4] if len(o)>1 else o)]
def go(va,variants,base=None):
    p=f'{R}/work/{va}/candidate.cpp'; base=base or open(p).read(); best=None
    for name,ed in variants:
        s=base
        for a,b in ed:
            if a not in s: print(name,'MISSING',a[:50]); break
            s=s.replace(a,b)
        else:
            o=run(va,s); print(name,':',' '.join(o)[:230],flush=True)
            if o and o[0].startswith('EQUAL'): return s
    open(p,'w').write(base)
