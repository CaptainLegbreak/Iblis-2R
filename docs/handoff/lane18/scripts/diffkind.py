"""diffkind.py k n out : compile every released near miss's best.cpp (share k of n), write the changed lines of each as one json line"""
import sys,os,glob,json,difflib,shutil
sys.path.insert(0,'/home/claude/scripts'); os.chdir('/home/claude/iblis-2r')
import mt
from common import compile_units
k,n,out=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3]
L=sorted(os.path.basename(os.path.dirname(f)) for f in glob.glob('queue/attempted/*/best.cpp'))[k::n]
os.makedirs(f'work/scan{k}',exist_ok=True)
o=open(out,'w')
for i in range(0,len(L),24):
    P=L[i:i+24]; S=[]
    for v in P:
        shutil.copy(f'queue/attempted/{v}/best.cpp',f'work/scan{k}/{v}.cpp'); S.append(f'work/scan{k}/{v}.cpp')
    try: done=compile_units(S)
    except Exception as e: print('batch',repr(e)[:100]); done={}
    for q in S:
        if done.get(q) and os.path.abspath(done[q])!=os.path.abspath(q[:-3]+'obj'): shutil.copy(done[q],q[:-3]+'obj')
    for v,s in zip(P,S):
        try:
            va='0x%016X'%int(v,16)
            if mt.size(va)>6000: continue
            a=mt.norm(mt.imgdis(va),base=int(va,16)); b=mt.norm(mt.ourdis(s,va))
            D=[l for l in difflib.unified_diff(a,b,lineterm='',n=0) if l[0] in '+-' and l[:3] not in('+++','---')]
            o.write(json.dumps([v,len(a),D[:60],len(D)])+'\n')
        except Exception as e: o.write(json.dumps([v,0,[repr(e)[:80]],-1])+'\n')
    o.flush()
