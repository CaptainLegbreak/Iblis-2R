import json
R=[]
for f in '01':
    for l in open('/root/x/nm/base.'+f):
        d,j=l.rstrip('\n').split('\t'); r=json.loads(j)
        if r: R.append((d,)+tuple(r))
print(len(R),'scored;', sum(r[1]<=3 for r in R),'<=3', sum(r[1]<=10 for r in R),'<=10', sum(r[1]==0 for r in R),'zero')
A=[r for r in R if r[3]!=r[4]]
A.sort(key=lambda r:r[1]/r[5])
print(len(A),'frame differs')
json.dump(A,open('/root/x/nm/frame.json','w')); json.dump(R,open('/root/x/nm/all.json','w'))
for r in A[:60]: print(r[0],r[1],'/',r[5],'ours',r[3],'orig',r[4])
