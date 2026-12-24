# os1.py VA [JOBS] [SECS]: every one-step rewrite of new/VA.cpp judged once (smooth judge), best ones listed; improved source to /tmp/os_VA.cpp; then pairs of the gains
import sys,os,time,random,multiprocessing as mp
sys.path[:0]=['/home/claude/iblis-2r/contrib/permute']; os.chdir('/home/claude/iblis-2r')
import steps
va=sys.argv[1]; J=int(sys.argv[2]) if len(sys.argv)>2 else 2; S=float(sys.argv[3]) if len(sys.argv)>3 else 600
def ev(b): 
    try: return steps.ev(va,b)
    except Exception as e: return []
if __name__=='__main__':
    t0=time.time(); src=open('/home/claude/new/%s.cpp'%va).read(); rnd=random.Random(1); tot=0; S0L=src.count('++nNone)')+src.count('--nOnce)')+src.count('++nTwice)')
    with mp.Pool(J) as P:
        b=ev([('base',src)])[0]; best=b; print('base',b[0],b[3][:150],flush=True); rd=0; seen={src}
        while time.time()-t0<S and best[0]>0:
            rd+=1; M=[]
            for k,t in steps.allm(best[2],int(va,16)):
                if t not in seen and len(t)<60000 and ('VanishingLoop' not in t and t.count('++nNone)')+t.count('--nOnce)')+t.count('++nTwice)')<=int(os.environ.get('LOOPS') or max(1,S0L)) and (os.environ.get('LOOPS') or not k.startswith('V'))): seen.add(t); M.append((k,t))
            rnd.shuffle(M); print('round',rd,len(M),'rewrites','%.0fs'%(time.time()-t0),flush=True)
            if not M: break
            R=[]; imp=False
            for r in P.imap_unordered(ev,[M[i:i+20] for i in range(0,len(M),20)]):
                tot+=20; R+=r or []
                if r and min(x[0] for x in r)<best[0]-3 or time.time()-t0>S: 
                    imp=True
                    if time.time()-t0>S: break
            R.sort(key=lambda x:x[0]); print('  ',[(x[0],x[1]) for x in R[:6]],tot,'%.0fs'%(time.time()-t0),flush=True)
            if R and R[0][0]<best[0]: best=R[0]; open('/tmp/os_%s.cpp'%va,'w').write(best[2]); print('best',best[0],best[1],best[3][:150],flush=True)
            else:
                eq=[x for x in R if x[0]==best[0]]
                if not eq: break
                best=rnd.choice(eq); print('neutral',best[1],flush=True)
