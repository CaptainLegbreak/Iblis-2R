import json,os,sys
R='/home/claude/iblis-2r/'
f=json.load(open(R+'build/functions.json'))
q={}
for d in ('matched','submitted','claimed','attempted','untried','waiting'):
    p=R+'queue/'+d
    if os.path.isdir(p):
        for x in [y for y in os.listdir(p) if y[0]!='.']: q.setdefault(int(x.split('.')[0],16),[]).append(d)
lib={}
g=None
def key(a):return a
rows=[]
for k in f:
    if isinstance(f[k],list) and k not in('note','image') and k!='fragments': rows+= [(int(str(x[0]),16) if isinstance(x[0],str) else x[0],x[1],x[2]) for x in f[k]]
print(len(rows))
for a in sys.argv[1:]:
    lo,hi=[int(z,16) for z in a.split('-')]
    for v,n,s in sorted(rows):
        if lo<=v<hi and not any(d in('matched','submitted') for d in q.get(v,[])): print('%X %5d %s %s'%(v,n,s,','.join(q.get(v,[]))))
