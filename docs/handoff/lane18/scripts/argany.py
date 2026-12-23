"""argany.py lo hi : near misses with an extra line that sets argument p, against every direct callee that no site sets p for and that never reads it"""
import sys; A_=sys.argv[:]; sys.argv=['x']; exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
lo,hi=int(A_[1]),int(A_[2]); out={}
def nargs_hint(l): return argof(l)
for r in sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1])):
    v,sz,D,c=r
    if not lo<=c<=hi: continue
    va='0x'+v.zfill(16)
    if (F.get(va) or {}).get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
    mi=[l[1:] for l in D if l[0]=='-']
    ps={argof(l[1:]) for l in D if l[0]=='+' and l[1:] not in mi and l!='+lea rdx, [G]'}-{None}
    # also moved ones: an extra copy of the same line
    if not ps: continue
    hits=[]
    for t in set(CG['callees'].get(va,[])):
        if t not in F: continue
        for p in ps:
            if (t,p) not in out:
                try: st,e=check(t,p); out[t,p]= st[0]>0 and st[1]==0 and p not in (T.get(t,{}).get('dropped') or []) and reads_first(t,p)==False
                except Exception: out[t,p]=False
            if out[t,p]: hits.append((t[-9:],p))
    if hits: print(v,sz,c,sorted(hits),flush=True)
