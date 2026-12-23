import sys,random,json,time; sys.path.insert(0,'/root/s/perm'); import perm
v,src,n,sd=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4])
random.seed(sd); t=time.time(); r=perm.run(v,open(src).read(),n); print(v,sd,r[1:],round(time.time()-t))
