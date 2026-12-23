import sys,os;sys.path[:0]=['/home/user/s','/home/claude/iblis-2r/tools'];os.chdir('/home/claude/iblis-2r')
import fam
from common import functions
P=sys.argv[1:]
for k,f in functions().items():
    va=int(k,16); n='%X'%va
    if any(os.path.exists('queue/%s/%s'%(q,n)) for q in('matched','submitted')) or f['size']>3500 or f['size']<40: continue
    t=' ; '.join(fam.dis(va,f['size']))
    if all(p in t for p in P): print(n,f['size'],'attempted' if os.path.exists('queue/attempted/'+n) else '')
