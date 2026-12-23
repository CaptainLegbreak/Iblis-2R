import json,csv,sys,collections
sys.path.insert(0,'/root/sweep'); 
W='/root/wt2/'; r=json.load(open('/root/sweep/newfn.json')); SZ={0x1402C07C0:132,0x140BB5580:260,0x1412ED2A0:144,0x141536E10:120}
OUT={0x140006830:'video codec assembly area',0x141436630:'ICU character lookup'}
add={x[0]:SZ.get(x[0],x[1]) for x in r if x[4]=='game' and x[0] not in OUT}
p=W+'build/functions.json'; raw=open(p).read(); d=json.loads(raw); assert raw==json.dumps(d,separators=(',',':'))
F=[e for e in d['functions'] if int(e[0],16) not in(0x1400712F1,0x1400ED7B7)]; assert len(F)==len(d['functions'])-2
old=[e for e in d['functions'] if e not in F]; print('out',old)
assert not {int(e[0],16) for e in F}&set(add)
F+= [['0x%016X'%a,n,'unattributed','leaf'] for a,n in add.items()]; F.sort(key=lambda e:int(e[0],16)); d['functions']=F
S=sorted([(int(e[0],16),e[1]) for e in F]+[(int(e[0],16),e[1]) for e in d['fragments']]); print('overlaps',[(hex(a),hex(b)) for (a,l),(b,_) in zip(S,S[1:]) if a+l>b])
open(p,'w',newline='').write(json.dumps(d,separators=(',',':')))
n=open(W+'names.csv',newline='').read().split('\n'); h,b=n[0],[x for x in n[1:] if x]; have={x[:18] for x in b}
b+=['0x%016X,sub_%016X,placeholder,,,,'%(a,a) for a in add if '0x%016X'%a not in have]; b.sort(key=lambda x:int(x[:18],16)); open(W+'names.csv','w',newline='').write('\n'.join([h]+b)+'\n'); print('names',len(b),'functions',len(F))
c=collections.Counter(e[2] for e in F); by=sum(e[1] for e in F); p=W+'build/config.json'; s=open(p).read(); C=json.loads(s)['stats']
for a,z in((C['total_functions'],len(F)),(C['code_bytes'],by)): s=s.replace(': %d,'%a,': %d,'%z,1)
s=s.replace('"unattributed": %d'%C['states']['unattributed'],'"unattributed": %d'%c['unattributed']); open(p,'w',newline='').write(s); assert json.loads(s)['stats']['states']==dict(c)
print(len(add),sum(add.values()),by)
import os
q=W+'queue/matched/'; ver=set()
for u in os.listdir(q):
    f=q+u+'/result.json'
    if os.path.exists(f): ver|={int(v,16) for v in json.load(open(f)).get('functions_verified') or [u]}
NT=('middleware','protected','missing')
def st(fs):
    t=[e for e in fs if e[2] not in NT]; v=[e for e in t if int(e[0],16) in ver]; return len(fs),len(t),len(v),sum(e[1] for e in t),sum(e[1] for e in v),sum(e[1] for e in fs)
for nm,fs in(('main',json.loads(raw)['functions']),('branch',F)):
    a=st(fs); print(nm,a,'targets %.3f%% of functions, %.3f%% of game bytes, %.3f%% of all'%(100*a[2]/a[1],100*a[4]/a[3],100*a[4]/a[5]))
print('already recorded with another unit',[hex(a) for a in add if a in ver], 'false ones verified', [e[0] for e in old if int(e[0],16) in ver])
json.dump(sorted(add.items()),open('/root/sweep/add.json','w'))
