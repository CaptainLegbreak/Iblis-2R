import cProfile,pstats,time
from score import *
v='1407CC770'; p=f'/root/s/pt/sc/{v}.cpp'; T=Target('0x'+v); dr=markers(p)
score(T,p,p[:-3]+'obj',dr)
t=time.time()
for _ in range(20): score(T,p,p[:-3]+'obj',dr)
print((time.time()-t)/20)
pr=cProfile.Profile(); pr.enable()
for _ in range(20): score(T,p,p[:-3]+'obj',dr)
pr.disable(); pstats.Stats(pr).sort_stats('tottime').print_stats(16)
