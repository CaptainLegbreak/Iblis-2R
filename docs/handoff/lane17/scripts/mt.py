"""mt.py FILE.cpp [regex]: compile with the project flags and print the disassembly of each function whose name matches"""
import sys,os,re,shutil
R='/home/claude/iblis-2r'; sys.path.insert(0,R+'/tools'); f0=os.path.abspath(sys.argv[1]); rx=sys.argv[2] if len(sys.argv)>2 else '.'
os.chdir(R)
from common import *
import capstone
d='/tmp/mt_%d'%os.getpid(); os.makedirs(d); f=d+'/v.cpp'; shutil.copy(f0,f)
ob=compile_units([f]).get(f)
if not ob:
    print('FAIL')
    for x in os.listdir(d):
        if not x.endswith('.cpp'): print(open(d+'/'+x,errors='replace').read()[:2000])
    sys.exit(1)
O=Obj(ob) if 'Obj' in globals() else None
if O is None:
    import coff; O=coff.Obj(ob)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
for s in O.symbols.values():
    if s['cls']==2 and s['sec']>0 and re.search(rx,s['name']):
        try: sec,x,y=O.extent(s)
        except Exception as e: continue
        print('==',s['name'][:60])
        for i in md.disasm(bytes(sec['data'][x:y]),0): print('  %3x %s %s'%(i.address,i.mnemonic,i.op_str))
