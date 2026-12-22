# climb.py N VA... : search statement orders of the constructor in fbest.cpp for the smallest difference
import sys,re,random,subprocess,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../..'))); random.seed(5)
def sc(v,s):
    open('work/%s/cl.cpp'%v,'w').write(s)
    o=subprocess.run([os.path.join(os.path.dirname(os.path.abspath(__file__)),'cmp.sh'),v,'cl'],env=dict(os.environ,D='1'),capture_output=True,text=True).stdout
    if o.split('\n')[0].startswith(('cl: EQUAL','cl: INCON')): return 0
    if 'DIFF' not in o[:200]: return 9999
    m=re.search(r'(\d+) byte\(s\) differ',o); m2=re.search(r'ours is (\d+) bytes, the original is (\d+)',o)
    n=sum(l[:1] in '<>' for l in o.split('\n') if l)
    return n+(int(m[1])/1000 if m else 1+abs(int(m2[1])-int(m2[2]))/10 if m2 else 5)
N=int(sys.argv[1])
for v in sys.argv[2:]:
    s=open('work/%s/fbest.cpp'%v).read(); m=re.search(r'(pFirst, pSecond\);\n)((?:    (?:pThis|memset).*\n|        (?:pThis|memset).*\n)+)',s)
    if not m: print(v,'no body'); continue
    st=m[2].splitlines(True); best=sc(v,s); b0=best; seen={tuple(st)}; n=0
    mk=lambda x,vol: (lambda t: t if vol is None else re.sub(r'const void\* (volatile )?pVtbl','const void* '+('volatile ' if vol else '')+'pVtbl',t))(s[:m.start(2)]+''.join(x)+s[m.end(2):])
    vol='volatile pVtbl' in s
    def moves():
        k=len(st); vi=[i for i,l in enumerate(st) if 'pVtbl' in l][0]
        A=[('v',j) for j in range(k)]; B=[(i,j) for i in range(k) for j in range(k) if i!=j]; random.shuffle(A); random.shuffle(B)
        yield ('vol',0)
        # interleave vtable moves with others
        for a,b in zip(A,B): yield (vi,a[1]); yield b
        yield from B[len(A):]
    imp=True
    while imp and n<N and best>0:
        imp=False
        for i,j in moves():
            if n>=N: break
            nv=vol; t=list(st)
            if i=='vol': nv=not vol
            else: x=t.pop(i); t.insert(j,x)
            if (tuple(t),nv) in seen: continue
            seen.add((tuple(t),nv)); n+=1; q=sc(v,mk(t,nv))
            if q<best: best=q; st=t; vol=nv; imp=True; open('work/%s/fclimb.cpp'%v,'w').write(mk(st,vol)); break
    print(v,b0,'->',best,'tries',n,flush=True)
