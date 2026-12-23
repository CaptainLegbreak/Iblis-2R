# wv.py : score variants with the wide room (whole match.py run each). from wv import run; run(v,{name:src})
import sys,re,os,io,contextlib,shutil; sys.path.insert(0,'/mnt/project-files/d2r/lane13/stackroom'); sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
import room_wide,match; room_wide.install()
from concurrent.futures import ProcessPoolExecutor
def f(j):
    v,k,s=j; d='work/%s/v_%s'%(v,k); os.makedirs(d,exist_ok=True); open(d+'/c.cpp','w').write(s)
    sys.argv=['m','0x'+v,'--scratch','--src',d+'/c.cpp']; b=io.StringIO()
    with contextlib.redirect_stdout(b),contextlib.redirect_stderr(b):
        try: match.main()
        except SystemExit: pass
        except Exception as e: print('EXC',e)
    shutil.rmtree(d); o=b.getvalue(); m=re.search(r'^(EQUAL|DIFF|INCONS\w+|COMPILE\w+)',o,re.M); st=m[1] if m else 'EXC '+o[-80:]
    og=int((re.findall(r'original is (\d+)',o) or [0])[0]); z=[abs(int(x)-og)+20 for x in re.findall(r'ours is (\d+)',o)] if og else []
    z+=[int(x)/10 for x in re.findall(r'(\d+) byte\(s\) differ',o)]
    return (0 if st in('EQUAL','INCONSISTENT') else min(z or [999]),k,st)
def run(v,V,top=12):
    with ProcessPoolExecutor(6) as ex: r=sorted(ex.map(f,[(v,k,s) for k,s in V.items()]))
    for x in r[:top]: print(*x)
    open('work/%s/wv.cpp'%v,'w').write(V[r[0][1]]); return r
