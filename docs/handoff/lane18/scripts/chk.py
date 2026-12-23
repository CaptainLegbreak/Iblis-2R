import sys; sys.path.insert(0,'/root/s/perm')
from perm import *
for v in sys.argv[1:]:
    b=open(f'/root/s/bases/{v}.cpp').read().replace('\r',''); t=open(f'{R}/work/{v}/candidate.cpp').read(); d='/root/s/perm/w/chk'; os.makedirs(d,exist_ok=True); print(v,unclean(d,b,t),warnings(d,t))
