# regs.py VA src.cpp : compile src and print how the image's registers map to ours at instructions that differ only in registers
import sys,os,re,collections,difflib
os.environ.pop('TMPDIR',None); sys.path.insert(0,'/root/s/perm'); import perm,score
va,src=sys.argv[1:3]; src=os.path.abspath(src); T=score.Target('0x'+va); d='/root/s/pv/%s/regs'%va; os.makedirs(d,exist_ok=True); p=d+'/a.cpp'; open(p,'w').write(open(src).read())
o=score.Obj(perm.compile_units([p])[p]); defs,refs=score.markers(p); f=score.find(o,defs,T.k); sec,a,b=o.extent(f); L=score.lst(sec['data'][a:b],0)
A=[score.shape(x[1]) for x in L]; B=[score.shape(t) for t in T.T]; C=collections.defaultdict(collections.Counter); same=0
for op,i,j,k,l in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes():
    if op!='equal': print(op,'ours',[x[1] for x in L[i:j]][:6],'image',T.T[k:l][:6]); continue
    for x,y in zip(range(i,j),range(k,l)):
        ra=re.findall(r'\b[a-z][a-z0-9]+\b',L[x][1]); rb=re.findall(r'\b[a-z][a-z0-9]+\b',T.T[y])
        for u,v in zip(ra,rb):
            if u in score.GROUP and v in score.GROUP: C[v][u]+=1
print('image reg -> ours'); 
for v in C: print(' ',v,dict(C[v]))
