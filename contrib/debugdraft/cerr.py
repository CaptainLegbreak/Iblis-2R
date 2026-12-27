import json,sys,re,collections,os
sys.path.insert(0,'.'); import judge
from multiprocessing import Pool
def f(p):
    ok,o=judge.common.compile_unit(p,p[:-4]+'.obj'); 
    L=[l for l in o.splitlines() if ' error ' in l or 'error C' in l]
    return p,L[:1] or [o[-200:]]
if __name__=='__main__':
    r=[x['src'] for x in json.load(open(sys.argv[2])) if x.get('err')=='compile'][:int(sys.argv[1])]
    c=collections.defaultdict(list)
    for p,l in Pool(4).imap(f,r):
        m=re.search(r'\((\d+)\): (?:fatal )?error (\w+): (.*)',l[0]); 
        k=(m[2]+' '+re.sub(r"'[^']*'",'Q',m[3]))[:80] if m else l[0][:80]
        ln=(open(p,errors='replace').read().split('\n')+['']*9999)[min(9000,int(m[1])-1)].strip()[:170] if m else ''
        c[k].append((os.path.basename(p),m and m[1],(m[3] if m else '')[:200],ln))
    for k,v in sorted(c.items(),key=lambda x:-len(x[1])):
        print(len(v),k)
        for x in v[:3]: print('     ',x)
