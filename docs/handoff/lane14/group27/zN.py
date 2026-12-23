import re,itertools
ns={};exec(open('/home/claude/s/zM.py').read(),ns)
base=[(l,x) for l,x in zip(ns['LAB'],ns['TEXTS']) if '|sw0|' in l and l.endswith('|') ]
TEXTS=[];LAB=[]
def f2(x,fn):
    i=x.index("Iterator_140183680 Find2("); j=x.index("struct Slot_140183680"); return x[:i]+fn(x[i:j])+x[j:]
def K(x,mode):
    if mode==0: return x
    if mode in(1,2,3,4):
        ty,use={1:("const unsigned long long key = nKey;",'key'),2:("W<unsigned long long> key = {nKey};",'key.v'),3:("const unsigned long long& key = nKey;",'key'),4:("unsigned long long key = nKey;",'key')}[mode]
        def g(f):
            i=f.index("        unsigned long long nBucket = Hash"); return f[:i]+"        "+ty+"\n"+f[i:].replace('nKey)','%s)'%use).replace('nKey == pNode','%s == pNode'%use)
        return f2(x,g)
    if mode in(5,6):
        ty={5:'unsigned long long nKey',6:'const unsigned long long nKey'}[mode]
        return x.replace("Iterator_140183680 Find2(const unsigned long long& nKey)","Iterator_140183680 Find2(%s)"%ty)
    if mode==7:  # wrapped key all through
        x=x.replace('unsigned long long nKey, Slot_140183680& tNew)','W<unsigned long long> nKey, Slot_140183680& tNew)').replace('(pMap, 0x825996A80BE4B12Eull, tNew)','(pMap, W<unsigned long long>{0x825996A80BE4B12Eull}, tNew)')
        i=x.index('GetOrAdd_140183680(Map'); return x[:i]+x[i:].replace('Find(nKey)','Find(nKey.v)').replace('Find2(nKey)','Find2(nKey.v)').replace('F9010(nKey,','F9010(nKey.v,')
def B(x,m):
    if m==0: return x
    a=re.search(r"nBucket = Hash_140183680\((\w+(?:\.v)?)\) & \((\S+) - 1\);",x[x.index('Find2(const') if 'Find2(const' in x else x.index('Find2(unsigned'):])
    if m==1: return f2(x,lambda f:f.replace(a[0],"nBucket = Hash_140183680(%s);\n        nBucket &= %s - 1;"%(a[1],a[2])))
    if m==2: return f2(x,lambda f:f.replace(a[0],"nBucket = (%s - 1) & Hash_140183680(%s);"%(a[2],a[1])))
def P(x,m):
    if m==0: return x
    if m==1: return f2(x,lambda f:re.sub(r"(\S+) = \{?&(\S+)\[nBucket\]\}?;",lambda k:k[0].replace('&%s[nBucket]'%k[2],'%s + nBucket'%k[2]),f))
    if m==2: return f2(x,lambda f:f.replace("nKey == ","").replace("pNode->nKey)","pNode->nKey == nKey)").replace("pNode.v->nKey)","pNode.v->nKey == nKey)"))
for (l,x),k,b,p in itertools.product(base,range(8),range(3),range(3)):
    if p==2 and k in(1,2,3,4,7): continue
    if (k>0)+(b>0)+(p>0)>2: continue
    try: y=P(B(K(x,k),b),p)
    except Exception as e: continue
    if y not in TEXTS: TEXTS.append(y);LAB.append(f'{l} k{k} b{b} p{p}')
