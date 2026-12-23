import json,sys,bisect,collections,re,csv
sys.path.insert(0,'/root/sweep'); import xref as X
r=json.load(open('/root/sweep/newfn.json')); L=[l for l in X.L if l[0] not in(0x1400712f1,0x1400ed7b7)]; A=[l[0] for l in L]; N={int(x['address'],16):x['module'] for x in csv.DictReader(open('/home/claude/iblis-2r/names.csv'))}
SZ={0x1402C07C0:132,0x140BB5580:260,0x1412ED2A0:144,0x141536E10:120}
out={'0x140006830':'video codec assembly area'}
def near(a,k=4):
    i=bisect.bisect_right(A,a); return [(l[2] if l[2]!='f' else 'frag')[:6]+('/'+N.get(l[0],'') if N.get(l[0]) else '') for l in L[max(0,i-k):i]],[ (l[2])[:6]+('/'+N.get(l[0],'') if N.get(l[0]) else '') for l in L[i:i+k]]
g=[x for x in r if x[4]=='game' or x[0] in(0x140A67070,0x140BB24C0,0x140AC1570)]
for x in g:
    if 0x140EAF200<=x[0]<0x140ED6000: continue
    b,f=near(x[0]); s=b+f
    if any(q[:6] in('middle','protec') for q in s): print('%X %d'%(x[0],x[1]),b,f,x[5][0])
print(collections.Counter(q for x in g if 0x140EAF200<=x[0]<0x140ED6000 for q in sum(near(x[0]),[])))
import importlib.util
src=open('/home/claude/iblis-2r/tools/survey.py').read(); m=re.search(r"^JUNK = .*?(?=^\w)",src,re.S|re.M); print(m[0][:300] if m else None)
