"""frames.py lo hi : near misses whose stack frame differs from the image's; prints both sizes and the callees whose args 5+ could explain it"""
import sys; A_=sys.argv[:]; sys.argv=['x']; exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
lo,hi=int(A_[1]),int(A_[2]); seen=set()
for r in sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1])):
    v,sz,D,c=r
    if not lo<=c<=hi or v in seen: continue
    seen.add(v); va='0x'+v.zfill(16)
    if (F.get(va) or {}).get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
    g=lambda s:[int(m[1],16) for l in D for m in [re.match(re.escape(s)+r'sub rsp, (0x[0-9a-f]+)$',l)] if m]
    a,b=g('-'),g('+')
    if len(a)==1==len(b) and a!=b: 
        sr=[]
        for t in set(CG['callees'].get(va,[])):
            if t in F:
                try: k=[p for p in range(4,9) if stack_read(t,p)]
                except Exception: k=[]
                dr=[p for p in (T.get(t,{}).get('dropped') or []) if p>3]
                if k or dr: sr.append((t[-9:],'reads',k,'dropped',dr))
        print(v,sz,c,hex(a[0]),'ours',hex(b[0]),sr,flush=True)
