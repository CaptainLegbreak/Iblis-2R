"""srcidx.py build | find PAT [PAT2..] : one pickle of every matched/submitted source, so searches take a second"""
import sys,os,pickle,re
Q='/home/claude/iblis-2r/queue/'; P='/tmp/srcidx.pkl'
if sys.argv[1]=='build':
    d=pickle.load(open(P,'rb')) if os.path.exists(P) else {}
    for q in('submitted','matched'):
        for v in os.listdir(Q+q):
            if v in d: continue
            f=f'{Q}{q}/{v}/candidate.cpp'
            if os.path.exists(f): d[v]=open(f,errors='replace').read()
    pickle.dump(d,open(P,'wb')); print(len(d))
else:
    d=pickle.load(open(P,'rb')); L=[re.compile(p,re.I) for p in sys.argv[2:]]
    H=[v for v,s in d.items() if all(p.search(s) for p in L)]; print(len(H),*sorted(H)[:60])
