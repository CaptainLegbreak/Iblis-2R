# sv.py src VARIANTS : score + the SIB bytes at the add_name compare
import sys; sys.argv=['x','pcre_compile2']+sys.argv[1:]
from clib import *; from concurrent.futures import ProcessPoolExecutor as P
t=open(sys.argv[2]).read(); exec(open(sys.argv[3]).read())
def one(a):
    try:
        r=score('pcre_compile2',a[1],'sv%d'%os.getpid()); s='/tmp/cl/141250D50.sv%d.obj'%os.getpid(); o=Obj(s); q=[x for x in o.functions() if x['name']=='pcre_compile2'][0]; D=o.sections[q['sec']-1]['data'][q['value']:]
        return r[:2],[i.op_str[9:] for i in md.disasm(D,0) if i.mnemonic=='cmp' and '+ 2]' in i.op_str][:1]
    except Exception as e: return 0,repr(e)[:80]
if __name__=='__main__':
    L=[('base',t)]+V(t)
    with P(4) as ex:
        for a,b in zip(ex.map(one,L),L): print(a,b[0])
