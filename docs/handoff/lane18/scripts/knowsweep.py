"""knowsweep.py lo hi out : contrib/callees.py over every open near miss: base distance and the best with solved callees in the unit"""
import sys,os,json,glob,re,time
A=sys.argv[:]; os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'contrib'); sys.path.insert(0,'tools'); sys.argv=['x','140000000']
import callees as C, multiprocessing as mp; from common import *
def one(v):
    try:
        s=open(f'queue/attempted/{v}/best.cpp').read()
        if 'opt:s' in s: return
        vs=[x for x in dict.fromkeys(re.findall(r';[ \t]*//\s*0x0*([0-9A-Fa-f]{8,9})\b',s)) if x!=v and C.src(x)]
        if not vs: return
        b=C.judge(v,s,'b')[:2]; R=[]
        for w in ([vs] if len(vs)>1 else [])+[[x] for x in vs[:6]]:
            t,u=C.build(s,w)
            if u and (tuple(u) not in [r[2] for r in R]):
                st,n,d=C.judge(v,t,'t'); R.append((n if n is not None else 999,st,tuple(u)))
        R.sort(key=lambda r:(r[1]!='EQUAL' and r[1]!='INCONSISTENT',r[0]))
        return v,b,R[:1]
    except Exception as e: return v,('ERR',repr(e)[:80]),[]
if __name__=='__main__':
    lo,hi=int(A[1]),int(A[2]); F=functions(); L=[]; seen=set()
    for r in sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1])):
        v,sz,D,c=r
        if not lo<=c<=hi or v in seen: continue
        seen.add(v)
        if (F.get('0x'+v.zfill(16)) or {}).get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json') or not os.path.exists(f'queue/attempted/{v}/best.cpp'): continue
        L.append(v)
    DONE=set()
    if os.path.exists(A[3]):
        for l in open(A[3]):
            try: DONE.add(json.loads(l)[0])
            except Exception: pass
    L=[v for v in L if v not in DONE]
    print(len(L),flush=True); o=open(A[3],'a')
    with mp.Pool(4) as p:
        for r in p.imap_unordered(one,L):
            if r: o.write(json.dumps(r)+'\n'); o.flush()
    o.write('"END"\n')
