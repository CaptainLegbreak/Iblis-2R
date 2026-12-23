import sys,os,glob,shutil; sys.path.insert(0,'/root'); from bt import *
V=sys.argv[1]; d='/root/x/ft/'+V; shutil.rmtree(d,ignore_errors=True); os.makedirs(d); ps=[]
for p in sorted(glob.glob('/root/ftdl/pp/%s/*.cpp'%V)): shutil.copy(p,d); ps.append(d+'/'+os.path.basename(p))
import inspect,common
r=compile_units(ps); print(type(r))
for p in ps:
    o=p.replace('.cpp','.obj'); print(os.path.basename(p),os.path.exists(o) and len(Obj(o).functions()))
