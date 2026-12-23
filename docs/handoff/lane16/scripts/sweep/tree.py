# audit of the tree as it stands: queue/matched against functions.json, names.csv, registry, hashes, markers
import json,os,re,hashlib,collections,csv,sys
from concurrent.futures import ProcessPoolExecutor
R='/home/claude/iblis-2r'; os.chdir(R)
def one(d):
    p='queue/matched/'+d; o={'d':d,'files':sorted(os.listdir(p))}
    try: s=open(p+'/candidate.cpp','rb').read()
    except Exception as e: s=None
    try: r=json.load(open(p+'/result.json')); 
    except Exception as e: r=None; o['rj']=str(e)
    if s is not None:
        o['size']=len(s); o['h']=[hashlib.sha256(s).hexdigest(),hashlib.sha256(s.replace(b'\r\n',b'\n')).hexdigest(),hashlib.sha256(s.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n')).hexdigest()]
        t=s.decode('utf8','replace'); o['mark']=bool(re.search(r'//\s*0x0*%s\b'%d.lstrip('0'),t,re.I)); o['conf']=('<<<<<<<' in t)
    else: o['size']=None
    if r is not None:
        o.update(status=r.get('status'),va=r.get('va'),fv=r.get('functions_verified'),sha=r.get('source_sha256'),verified=r.get('verified'),verifier=r.get('verifier'),build=r.get('build'))
    return o
if __name__=='__main__':
    ds=[d for d in os.listdir('queue/matched') if os.path.isdir('queue/matched/'+d)]
    with ProcessPoolExecutor(4) as ex: O=list(ex.map(one,ds,chunksize=500))
    json.dump(O,open('/root/sweep/tree.json','w'))
    k=lambda x:'0x%016X'%int(x,16)
    F={e[0]:e for e in json.load(open('build/functions.json'))['functions']}
    print('dirs',len(ds),'nondir',[d for d in os.listdir('queue/matched') if d not in set(ds)][:5])
    print('no source',[o['d'] for o in O if o['size'] is None]); print('empty/tiny',[(o['d'],o['size']) for o in O if o['size'] is not None and o['size']<20])
    print('bad result',[(o['d'],o.get('rj')) for o in O if 'rj' in o][:20])
    print('conflict text',[o['d'] for o in O if o.get('conf')])
    print('no marker',len([o for o in O if o['size'] and not o['mark']]),[o['d'] for o in O if o['size'] and not o['mark']][:20])
    hm=[o for o in O if o.get('sha') and o['size'] and o['sha'] not in o['h']]; print('hash differs',len(hm),[(o['d'],o['verified'],o['verifier']) for o in hm][:30]); print('no hash',sum(1 for o in O if not o.get('sha')))
    print('status',collections.Counter(o.get('status') for o in O),'build',collections.Counter(o.get('build') for o in O)); print('no verified time',[o['d'] for o in O if not o.get('verified')][:20],sum(1 for o in O if not o.get('verified')))
    print('va differs',[(o['d'],o.get('va')) for o in O if o.get('va') and k(o['va'])!=k(o['d'])][:20])
    print('dir not in fv',len([1 for o in O if o.get('fv') and k(o['d']) not in map(k,o['fv'])]),[(o['d'],o['fv'][:3]) for o in O if o.get('fv') and k(o['d']) not in map(k,o['fv'])][:10])
    V=collections.Counter(); 
    for o in O:
        for v in o.get('fv') or [o['d']]: V[k(v)]+=1
    own={k(d) for d in ds}
    print('distinct verified',len(V),'dirs',len(own),'covered only by another unit',len(set(V)-own)); 
    print('dirs not in functions.json',[d for d in sorted(own-set(F))][:20]); print('verified not in functions.json',len(set(V)-set(F)),sorted(set(V)-set(F))[:20])
    nt=[v for v in V if v in F and F[v][2] in('middleware','protected','missing')]; print('recorded but not a target',len(nt),[(v,F[v][2]) for v in sorted(nt)][:20], len([v for v in nt if v in own]))
    cnt=collections.Counter()
    for v in V:
        if v in F: cnt[F[v][2]]+=1
    print(cnt)
