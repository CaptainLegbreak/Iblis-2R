"""finalize.py: (1) keep the fixed sources, (2) after port.py apply them, (3) docs and leftovers. Run in the 91923 worktree.
   save | apply | leftovers RESULTFILE..."""
import os,sys,json,re,shutil,hashlib,time,collections
P='/home/claude/work311/port/'; W='/home/claude/iblis-nw/'; H=lambda t:hashlib.sha1(t.encode('utf-8','surrogateescape')).hexdigest()
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape').read()
def wr(p,t): os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='utf-8',errors='surrogateescape').write(t)
m=sys.argv[1]
if m=='save':        # PORTED = a fresh, untouched port in another folder
    fresh=sys.argv[2]; j={}; n=0
    for v in os.listdir(W+'queue/matched'):
        a,b=W+'queue/matched/%s/candidate.cpp'%v,fresh+'/queue/matched/%s/candidate.cpp'%v
        if os.path.exists(a) and os.path.exists(b):
            x,y=rd(a),rd(b)
            if x!=y: wr(P+'fixed/%s.cpp'%v,x); j[v]=H(y); n+=1
    json.dump(j,open(P+'fixed.json','w')); print('kept',n)
elif m=='apply':
    j=json.load(open(P+'fixed.json')); c=collections.Counter()
    for v,h in j.items():
        p=W+'queue/matched/%s/candidate.cpp'%v
        if not os.path.exists(p): c['gone']+=1; continue
        if H(rd(p))!=h: c['changed since']+=1; continue
        wr(p,rd(P+'fixed/%s.cpp'%v)); c['applied']+=1
    print(c)
elif m=='leftovers':
    st={}
    for f in sys.argv[2:]:
        for l in open(f):
            q=l.rstrip('\n').split(' ',2); st[q[0]]=(q[1],q[2] if len(q)>2 else '')
    n=0; now=time.strftime('%Y-%m-%d %H:%M:%S',time.gmtime())
    for v,(s,w) in st.items():
        d=W+'queue/matched/'+v
        if s in('EQUAL','INCONSISTENT') or not os.path.isdir(d): continue
        r=json.load(open(d+'/result.json')); a=W+'queue/attempted/'+v; os.makedirs(a,exist_ok=True); hp=a+'/history.json'
        h=json.load(open(hp)) if os.path.exists(hp) else []
        w=re.sub(r'^(as-is\d+|nochange|open \S+|solved\d+)\s*(\[[^\]]*\])?\s*','',w)
        h.append(dict(chat='port-91923',contributor=r.get('contributor'),claimed='',released=now,compiles=1,distance=None,last_problem=w[:300],reason='ported from build 95032, where this source matched exactly; 91923 has another version of the function. Start from best.cpp and change what differs: '+w[:200]))
        json.dump(h,open(hp,'w'),indent=1); shutil.move(d+'/candidate.cpp',a+'/best.cpp'); shutil.rmtree(d); n+=1
    print('moved to attempted',n)
