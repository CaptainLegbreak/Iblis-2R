"""redr4.py out.jsonl : redraft (100,101 and the best T) of functions touched by changed helpers (hfix/), byte returns, or changed links (chg.json: debug addresses); sources go to $WC"""
import sys,json,os,re,run
out=sys.argv[1]; D={}
for f in ('a7.jsonl','b7.jsonl'):
    for l in open(f): y=json.loads(l); D[y['r'],y['T']]=y
b={y['r']:y for y in json.load(open('best.json'))}
done=json.load(open('done.json')); o={r[0] for r in json.load(open('../open.json'))}
H=set(x[:-4] for x in os.listdir('hfix')); G=set(json.load(open('chg.json'))) if os.path.exists('chg.json') else set()
RX=re.compile(r'__forceinline bool \w+\([^)]*\) \{ return \(bool\)(?!dbg_140388CA0)dbg_')
had={(y['r'],y['T']) for y in map(json.loads,open(out))} if os.path.exists(out) else set(); S={}; NH=set(json.load(open('nohalt.json')))
for (r,T),y in D.items():
    if r in done or r not in o or 'src' not in y or not os.path.exists(y['src']): continue
    t=open(y['src']).read(); ns=set(re.findall(r'\nnamespace dbg_(\w+) \{',t))
    if ns&(H|G) or set(y.get('bind') or {})&G or RX.search(t) or y['d'] in H or r in NH: S.setdefault(r,(y['osize'] if 'osize' in y else 9999,y['d']))
J=[(r,d,T) for r,(z,d) in sorted(S.items(),key=lambda x:x[1][0]) for T in sorted({100,101}|({b[r]['T']} if r in b else set())) if (r,T) not in had]
print(len(S),len(J),flush=True)
if len(sys.argv)<3: run.run(J,12,int(os.environ.get('JOBS','3')),'r4',log=out); print('end')
