"""cls.py res.jsonl lo : what still differs in near drafts"""
import sys,json,re,difflib,os,run as RR,judge
from judge import *
from collections import Counter,defaultdict
f,lo=sys.argv[1],float(sys.argv[2]); done=json.load(open('done.json')); B={}
for l in open(f):
    y=json.loads(l)
    if y.get('ratio',0)>=lo and y['ratio']<1 and y['r'] not in done and y.get('src') and y['ratio']>B.get(y['r'],{}).get('ratio',0): B[y['r']]=y
os.makedirs('/tmp/cls',exist_ok=True); P={}
for r,y in B.items(): p=f'/tmp/cls/{r}.cpp'; open(p,'w').write(open(y['src']).read() if y['src'][0]=='/' and len(y['src'])<200 else y['src']); P[r]=p
RR.init()
O={}
ps=list(P.values())
for i in range(0,len(ps),12): O.update(RR.compile_all(ps[i:i+12]))
R=re.compile(r'\b(r[a-ds][xip]|r[ds]il?|e[a-ds][xip]|e[ds]i|rbp|ebp|bpl|[a-d][lx]|[ds]il|r\d+[dwb]?|xmm\d+)\b')
C=defaultdict(list)
for r,p in P.items():
    o=O.get(p)
    if not o: C['nocompile'].append(r); continue
    try:
        ob=Obj(o); s=target(ob,p,r); b,rel=ours(ob,s); a=decode(b,0x10000000,rel); q=odec(r)
    except Exception as e: C['err'].append(r); continue
    A=[x[0] for x in a]; Q=[x[0] for x in q]; sm=difflib.SequenceMatcher(None,A,Q,autojunk=False)
    da=[];dq=[]
    for t,i1,i2,j1,j2 in sm.get_opcodes():
        if t!='equal': da+=A[i1:i2]; dq+=Q[j1:j2]
    n=len(da)+len(dq); ca,cq=Counter(da),Counter(dq)
    if not n: k='same text'
    elif ca==cq: k='order'
    else:
        ea=list((ca-cq).elements()); eq=list((cq-ca).elements())
        g=lambda l:sorted(R.sub('R',x) for x in l); h=lambda l:sorted(re.sub(r'0x[0-9a-f]+|\b\d+\b','N',R.sub('R',x)) for x in l)
        if g(ea)==g(eq): k='registers'
        elif h(ea)==h(eq): k='numbers'
        elif len(ea)+len(eq)<=4: k='few: -'+' | '.join(sorted(ea))+' + '+' | '.join(sorted(eq))
        elif not ea: k='missing'
        elif not eq: k='extra'
        else: k='mixed'
    C[k].append((r,n))
json.dump(C,open('cls.json','w'))
for k,v in sorted(C.items(),key=lambda z:-len(z[1])): print(len(v),k[:150],v[:4])
