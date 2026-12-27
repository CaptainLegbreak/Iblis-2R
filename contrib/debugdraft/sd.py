"""sd.py va file.cpp : code of a source file beside the image's"""
import sys,run,judge,difflib
def nm(x): return x[0] if isinstance(x,tuple) else hex(x) if isinstance(x,int) else ''
def show(v,p,ctx=2):
    o=run.compile_all([p]).get(p)
    if not o: print('compile fail'); return
    ob=judge.Obj(o); y=judge.target(ob,p,v); b,rel=judge.ours(ob,y); a=judge.decode(b,0x10000000,rel); a=judge.stripdrop(a) or a; q=judge.odec(v)
    sm=difflib.SequenceMatcher(None,[x[0] for x in a],[x[0] for x in q],autojunk=False); print('=====',v,len(a),len(q),round(sm.ratio(),4))
    for tag,i1,i2,j1,j2 in sm.get_opcodes():
        if tag=='equal':
            z=a[i1:i2]
            for x in (z if len(z)<=2*ctx else z[:ctx]+[('...',0,0,'')]+z[-ctx:]): print('    ',x[0].ljust(48),nm(x[3])[:60])
        else:
            for x in a[i1:i2]: print('  - ',x[0].ljust(49),nm(x[3])[:60])
            for x in q[j1:j2]: print('  + ',x[0].ljust(49),nm(x[3])[:60])
if __name__=='__main__': show(sys.argv[1],sys.argv[2])
