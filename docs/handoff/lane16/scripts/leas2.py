# frame.py VA gen.py : frame size (sub rsp) per variant
import sys,os,re,importlib.util
os.environ.pop('TMPDIR',None); sys.path.insert(0,'/root/s/perm'); import perm,score
va=sys.argv[1]; sp=importlib.util.spec_from_file_location('g',sys.argv[2]); g=importlib.util.module_from_spec(sp); sp.loader.exec_module(g)
T=score.Target('0x'+va); d='/root/s/pv/%s/fr'%va; os.makedirs(d,exist_ok=True); it=list(g.gen())
for a in range(0,len(it),24):
    ch=it[a:a+24]; ps=[]
    for k,(l,t) in enumerate(ch): p=d+'/v%d.cpp'%k; open(p,'w').write(t); ps.append(p)
    r=perm.compile_units(ps)
    for p,(l,t) in zip(ps,ch):
        try:
            defs,refs=score.markers(p); o=score.Obj(r[p]); f=score.find(o,defs,T.k); sec,x,y=o.extent(f); L=score.lst(sec['data'][x:y],0)
            fr=[z[1] for z in L if z[1].startswith('sub rsp')]; sl=[(z[1][:1]+re.search(r"0x(\w+)\]",z[1])[1]) for z in L if re.match(r"lea r\w+, \[rsp|mov qword ptr \[rsp \+ 0x[3456]",z[1])]
            print(l,fr,' '.join(sl),round(score.score(T,p,r[p],(defs,refs)),1))
        except Exception as e: print(l,'ERR',str(e)[:80])
