# smooth score of every attempted function's best.cpp: score_all.py OUT
import sys,os,json,multiprocessing as mp
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.dirname(os.path.dirname(H))
sys.path[:0]=[H]
import steps,automut
def go(c):
    res=[]
    for v,s in c:
        try: r=steps.ev(automut.va_key('0x'+v),[('b',s)])
        except Exception as e: r=[]
        res.append((v,r[0][0] if r else None,len(s),r[0][3][:80] if r else ''))
    return res
if __name__=='__main__':
    os.chdir(automut.R); os.makedirs(automut.TMP,exist_ok=True); out=sys.argv[1]
    have={json.loads(l)[0] for l in open(out)} if os.path.exists(out) else set()
    done=set(os.listdir('queue/matched'))|set(os.listdir('queue/submitted'))|{x.split('.')[0] for x in os.listdir('queue/claimed')}
    J=[]
    for v in sorted(os.listdir('queue/attempted')):
        p=f'queue/attempted/{v}/best.cpp'
        if v in have or v in done or not os.path.exists(p): continue
        J.append((v,open(p,errors='replace').read()))
    print(len(J),flush=True); C=[J[i:i+6] for i in range(0,len(J),6)]
    with mp.Pool(4) as P, open(out,'a') as o:
        for r in P.imap_unordered(go,C):
            for x in r: o.write(json.dumps(x)+'\n')
            o.flush()
