#!/usr/bin/env python3
"""Find where a near miss needs scheduling barriers: python3 contrib/barriers.py <results.jsonl> <VA>[=source.cpp]...

Many near misses have the original's instructions in another order: a store or a load that ours moves over its neighbours, where
the original's compiler could not or did not. `_ReadWriteBarrier();` between two statements makes no code and stops such moves.
This tries one after every statement of the target and of the bodies inlined into it, keeps the best place, and goes on from there
(up to ROUNDS=6 barriers). When no single place helps it tries pairs. match.py's own comparison ranks them.

It takes queue/attempted/<VA>/best.cpp or the source you name, and writes a line per function to <results.jsonl>: base and best
distance (best 0 = bytes equal), the lines the barriers follow, and "src". Claim the functions first (claim.py). In the source you
submit, say that the barriers are not original (docs/MATCHING_LESSONS.md, "Barriers"). JOBS=<processes> (2).
"""
import sys,os,re,json,time,random,shutil,tempfile
if __name__=='__main__' and len(sys.argv)<3: sys.exit(__doc__)
OUT=os.path.abspath(sys.argv[1]) if len(sys.argv)>1 else None; ARGS=[a.split('=')[0]+('='+os.path.abspath(a.split('=')[1]) if '=' in a else '') for a in sys.argv[2:]]
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); sys.argv=[sys.argv[0],'x','y']
import automut as A
B='_ReadWriteBarrier();'
def gaps(s):
    """offsets just after each statement (or opening brace) of a function body"""
    st=[]; r=[]; i=0; n=len(s); par=0; last=0
    while i<n:
        c=s[i]
        if s.startswith('//',i): i=s.find('\n',i); i=n if i<0 else i; continue
        if s.startswith('/*',i): i=s.find('*/',i)+2; continue
        if c=='#' and s[:i].rstrip(' \t')[-1:] in('\n',''):
            while s.find('\n',i)>0 and s[s.find('\n',i)-1]=='\\': i=s.find('\n',i)+1
            i=s.find('\n',i); i=n if i<0 else i; continue
        if c in '"\'':
            j=i+1
            while s[j]!=c: j+=2 if s[j]=='\\' else 1
            i=j+1; continue
        if c=='(': par+=1
        elif c==')': par-=1
        elif c=='{':
            h=re.sub(r'//[^\n]*','',s[last:i]).strip()
            if re.search(r'\b(struct|class|union|enum|namespace)\b[^()]*$',h) or h.endswith('"C"'): k='d'
            elif h.endswith('=') or h.endswith(',') or h.endswith('return') or par: k='i'
            else: k='f'
            st.append((k,par)); par=0 if k!='i' else par
            if k=='f': r.append(i+1)
            last=i+1
        elif c=='}':
            if st: par=st.pop()[1]
            last=i+1
        elif c==';' and par==0:
            if st and st[-1][0]=='f' and not re.match(r'\s*(return|break|continue|goto|typedef|extern|using)\b',re.sub(r'//[^\n]*','',s[last:i])): r.append(i+1)
            last=i+1
        i+=1
    return r
def put(s,at):
    for k in sorted(at,reverse=True): s=s[:k]+' '+B+s[k:]
    return s
def head(s):
    if re.search(r'void\s+(__cdecl\s+)?_ReadWriteBarrier',s) or 'intrin.h' in s: return s
    m=re.match(r'(?:[ \t]*//[^\n]*\n|\s*\n)*',s); k=0
    for x in re.finditer(r'^// iblis: (std|lang|eh|opt)[^\n]*\n',s,re.M): k=max(k,x.end())
    return s[:k]+'extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n'+s[k:]
def one(a):
    va,src=a; t0=time.time(); src=head(src); D=tempfile.mkdtemp(prefix='bar_%s_'%va[-9:],dir=A.TMP); pre={}
    A.consistency.check=lambda *x,**k: []; A.headers.probe=lambda *x,**k: []
    def cu(s,o,extra=()):
        if s in pre:
            if pre[s]!=o: shutil.copy(pre[s],o)
            return True,''
        return A._cu(s,o,extra)
    A.match.compile_unit=cu; cnt=[0]
    def ev(L):
        fs=[]; cnt[0]+=1
        for i,at in enumerate(L):
            f=f'{D}/r{cnt[0]}_{i}.cpp'; open(f,'w').write(put(src,at)); fs.append(f)
        done={}; res=[]
        for j in range(0,len(fs),25): done.update(A.compile_units(fs[j:j+25]))
        for at,f in zip(L,fs):
            o=done.get(f)
            if not o: res.append((99999,at,'nocompile')); continue
            os.rename(o,o+'.x'); pre[f]=o+'.x'; st,d,p=A.judge(va,f); res.append((d,at,p)); pre.pop(f); os.remove(o+'.x')
        return sorted(res,key=lambda x:(x[0],len(x[1])))
    try:
        b=ev([()])[0]; best=b; G=gaps(src); n=1; rnd=random.Random(1); full=False
        if len(G)>150: G=G[-150:]
        for rd in range(int(os.environ.get('ROUNDS','6'))):
            if best[0]==0: break
            L=[best[1]+(g,) for g in G if g not in best[1]]+[tuple(x for x in best[1] if x!=y) for y in best[1]]
            r=ev(L); n+=len(L)
            if r and r[0][0]<best[0]: best=r[0]; continue
            if full: break
            full=True; same=[x[1][-1] for x in r if x[0]==best[0] and x[1]][:0]; good=[x[1][-1] for x in r if x[1] and x[0]<99999][:16]
            P=[best[1]+(x,y) for i,x in enumerate(good) for y in good[i+1:]]; rnd.shuffle(P); P=P[:120]
            r=ev(P); n+=len(P)
            if r and r[0][0]<best[0]: best=r[0]; full=False; continue
            break
        ln=[src[:k].count('\n')+1 for k in sorted(best[1])]
        return dict(va=va,base=b[0],best=best[0],lines=ln,n=n,t=round(time.time()-t0,1),src=put(src,best[1]) if best[0]<b[0] else None,msg=best[2])
    except Exception as e: return dict(va=va,base=None,best=99999,msg=repr(e)[:200])
    finally: shutil.rmtree(D,ignore_errors=True)
if __name__=='__main__':
    os.makedirs(A.TMP,exist_ok=True); w=[]
    for a in ARGS:
        v=a.split('=')[0].upper().replace('0X','').lstrip('0'); p=a.split('=')[1] if '=' in a else f'{A.R}/queue/attempted/{v}/best.cpp'
        w.append(('0x%016X'%int(v,16),open(p).read()))
    with A.mp.Pool(int(os.environ.get('JOBS','2'))) as p, open(OUT,'a') as o:
        for r in p.imap_unordered(one,w): o.write(json.dumps(r)+'\n'); o.flush(); print(r['va'],r['base'],'->',r['best'],r.get('lines'),r.get('n'),r.get('t'),r['msg'][:90],flush=True)
