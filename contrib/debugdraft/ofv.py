"""ofv.py : votes for member offsets that moved between Debug and Release, per inlined helper -> ofv.json"""
import json,re,os,collections,sys
import run,judge,offs,gen
from multiprocessing import Pool
OFF=re.compile(r';[ \t]*//[ \t]*\+?0x([0-9A-Fa-f]+)\b')
def one(y):
    p=y['src']; o=p[:-4]+'.obj'
    if not os.path.exists(o): return None
    try:
        ob=judge.Obj(o); s=judge.target(ob,p,y['r']); b,rel=judge.ours(ob,s); a=judge.decode(b,0x10000000,rel); a=judge.stripdrop(a) or a; q=judge.odec(y['r']); ch,same=offs.deltas(a,q)
    except Exception: return None
    t=open(p).read()
    return y['r'],[[u,v,n] for (u,v),n in ch.items()],[[u,n] for (u,_),n in same.items()],sorted(set(re.findall(r'\nnamespace dbg_(\w+) \{',t)))
if __name__=='__main__':
    B={}
    for f in ('a7.jsonl','b7.jsonl'):
        if os.path.exists(f):
            for l in open(f):
                y=json.loads(l)
                if y.get('ratio',0)>max(.4,B.get(y['r'],{}).get('ratio',0)): B[y['r']]=y
    L=list(B.values()); print(len(L),flush=True)
    V=collections.defaultdict(lambda:[collections.Counter(),collections.Counter()]); n=0; O={}
    with Pool(3,run.init) as P:
        for x in P.imap_unordered(one,L,8):
            if not x: continue
            n+=1; r,ch,sm,hs=x; sm=dict(sm)
            for h in hs:
                if h not in O: O[h]={int(z,16) for z in OFF.findall((gen.raw(h) or '').split('\n// 0x')[0])}
                for u,v,k in ch:
                    if u in O[h]: V[h][0][f'{u}>{v}']+=1
                for u in sm:
                    if u in O[h]: V[h][1][str(u)]+=1
    print(n); json.dump({h:[dict(a),dict(b)] for h,(a,b) in V.items()},open('ofv.json','w'))
    Z=[(c,b[k.split('>')[0]],h,k) for h,(a,b) in V.items() for k,c in a.items() if c>=2 and c>.7*(c+b[k.split('>')[0]])]
    Z.sort(reverse=True); print(len(Z)); 
    for z in Z[:60]: print(*z)
