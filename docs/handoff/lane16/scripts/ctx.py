# ctx.py CALLEE [n]: n instructions before each call site
import sys,json,bisect; sys.path.insert(0,'/root/scripts'); import objcmp,subprocess
from capstone import *
t=int(sys.argv[1],16); n=int(sys.argv[2]) if len(sys.argv)>2 else 10
F=sorted((int(f[0],16),f[1]) for f in json.load(open(objcmp.R+'build/functions.json'))['functions'])
out=subprocess.run(['python3','/root/scripts/sites.py',sys.argv[1]],capture_output=True,text=True).stdout
for s in eval(out.split(' ',1)[1]):
    s=int(s,16); i=bisect.bisect_right(F,(s,1<<60))-1; va,sz=F[i]; o=objcmp._off(va)
    L=[x for x in Cs(CS_ARCH_X86,CS_MODE_64).disasm(objcmp._d[o:o+sz],va) if x.address<=s]
    print('-- %X in %X'%(s,va)); print('\n'.join('   %X %s %s'%(x.address,x.mnemonic,x.op_str) for x in L[-n-1:-1]))
