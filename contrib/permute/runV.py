# vanishing loops (contrib/vecgen/vanish.py) on improved sources: runV.py IN.jsonl OUT  (IN rows: va, src, best)
import sys,os,json,re,runpy,multiprocessing as mp,time
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.dirname(os.path.dirname(H))
sys.path[:0]=[R+'/contrib',R+'/tools',H]
import automut
code=open(R+'/contrib/vecgen/vanish.py').read().replace("s=open(f'work/{va}/candidate.cpp').read()","s=SRC").replace('import re,sys,os\nva=sys.argv[1]; ','import re,sys,os\n')
def muts(src,va=None):
    g={'SRC':src,'__name__':'v'}
    try: exec(code,g)
    except Exception as e: return []
    return [(k,v[0][1]) for k,v in g['V'].items() if v]
automut.muts=muts
def go(j): return automut.one(j)
if __name__=='__main__':
    os.makedirs(automut.TMP,exist_ok=True); lim=int(os.environ.get('LIM','400')); out=sys.argv[2]
    have={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    jobs=[(automut.va_key('0x'+x['va']),x['src'],lim,1) for x in map(json.loads,open(sys.argv[1])) if x['va'] not in have]
    with mp.Pool(int(os.environ.get('JOBS','3'))) as P, open(out,'a') as o:
        for r in P.imap_unordered(go,jobs):
            r['va']=automut.short(r['va']); o.write(json.dumps(r)+'\n'); o.flush()
            print(r['va'],r['base'],'->',r['best'],r['how'],r['n'],r['t'],flush=True)
