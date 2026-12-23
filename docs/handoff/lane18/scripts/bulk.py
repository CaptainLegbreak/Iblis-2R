"""bulk.py VA FILES : search distance of many sources, best first"""
import sys,os; sys.path.insert(0,'/root/s/perm')
from perm import evalb,Target,markers
v=sys.argv[1]; F=sys.argv[2:]; TT=Target('0x'+v); d='/root/s/perm/w/k'+v; os.makedirs(d,exist_ok=True); T=[open(f).read() for f in F]; dr=markers(F[0]); S=[]
for i in range(0,len(T),40): S+=evalb(TT,d,T[i:i+40],dr)
for s,f in sorted(zip(S,F))[:int(os.environ.get('N','8'))]: print(round(s,2),os.path.basename(f))
