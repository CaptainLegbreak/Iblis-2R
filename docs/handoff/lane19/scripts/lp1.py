# lp1.py VA [JOBS] [ROUNDS]: one (then a second) empty loop at every place of new/VA.cpp; a match goes to /tmp/lp_VA.cpp with its label
import sys,os,re,random,multiprocessing as mp,time
sys.path[:0]=['/home/claude/iblis-2r/contrib/permute']; os.chdir('/home/claude/iblis-2r')
import steps
va=sys.argv[1]; J=int(sys.argv[2]) if len(sys.argv)>2 else 2; RD=int(sys.argv[3]) if len(sys.argv)>3 else 2
SRC=os.environ.get('SRCF','/home/claude/new/%s.cpp'%va)
def ev(b):
    try: return steps.ev(va,b)
    except Exception as e: return []
def gen(s):
    o=[];seen=set()
    for k,t in steps.V0(s,int(va,16)):
        if k.startswith('a'): continue
        t=re.sub(r'static __forceinline int VanishingLoop[^\n]*\n','',t)
        if t!=s and t not in seen: seen.add(t); o.append((k,t))
    return o
def label(t):
    return re.sub(r'(?m)^( *)(for \(int n(None|Twice|Once) = [^\n]*\{\})',r'\1// non-original, no code: an empty loop; it settles which registers the values around it get.\n\1\2',t)
if __name__=='__main__':
    t0=time.time(); src=open(SRC).read()
    with mp.Pool(J) as P:
        b=ev([('base',src)])[0]; print(va,'base',b[0],flush=True); cur=[b]
        for rd in range(RD):
            M=[]
            for c in cur: M+=gen(c[2])
            random.Random(1).shuffle(M); R=[]
            for r in P.imap_unordered(ev,[M[i:i+20] for i in range(0,len(M),20)]):
                R+=r or []
                if r and min(x[0] for x in r)==0: break
            R.sort(key=lambda x:x[0]); print(va,'round',rd+1,len(M),[(x[0],x[1]) for x in R[:5]],'%.0fs'%(time.time()-t0),flush=True)
            if not R: break
            if R[0][0]<b[0] or rd==0: open('/tmp/lp_%s.cpp'%va,'w').write(label(R[0][2]))
            if R[0][0]==0: print(va,'MATCH',flush=True); break
            cur=[x for x in R if x[0]<b[0]][:2]
            if not cur: break
