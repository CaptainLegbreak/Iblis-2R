import sys,os; sys.path.insert(0,'/root/pcre'); import gen as G
q='/home/claude/iblis-2r/queue/'
for n,v in sorted(G.FN.items(),key=lambda x:x[1]):
    k='%X'%v
    if n in G.MAP and not any(os.path.exists(q+d+k) for d in('matched/','submitted/')) and not os.path.exists('/root/pcre/ok/%s.cpp'%k): print(k,n)
