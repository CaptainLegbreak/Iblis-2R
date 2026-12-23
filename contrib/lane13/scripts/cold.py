# cold.py VA file... : for ours (scratch obj, relinked sizes ignored) and the original: order of cold blocks by the source order of their first jump
import sys,re,subprocess
sys.path[:0]=['/home/claude/iblis-2r/tools','/home/claude/iblis-2r/contrib/families/near']
from img import rd
from common import Obj,markers,functions,va_key,undecorate_base
from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_64)
def order(code):
    I=list(md.disasm(code,0)); J=[(i.address,int(i.op_str,16)) for i in I if i.mnemonic[0]=='j' and i.op_str.startswith('0x')]
    end=max([i.address for i in I if i.mnemonic=='ret'] or [0])
    seen=[]; 
    for a,t in J:
        if t>end and a<end and t not in seen: seen.append(t)
    return ' '.join('%s'%(sorted(seen).index(t)) for t in seen)
import os; os.chdir("/home/claude/iblis-2r")
v=sys.argv[1]; F=functions(); sz=F['0x%016X'%int(v,16)]['size']
print('orig',order(rd(int(v,16),sz)))
for f in sys.argv[2:]:
    p='/home/claude/iblis-2r/work/%s/%s'%(v,f)
    subprocess.run(['/root/s/m.sh',v,f],capture_output=True)
    o=Obj(p+'.obj'); defs,_=markers(p+'.cpp')
    t=[k for k,w in defs.items() if va_key(w)==va_key(v)][0]
    q=[s for s in o.functions() if undecorate_base(s['name']).split('::')[-1]==t.split('::')[-1]][0]
    sec,x,y=o.extent(q); print(f,order(sec['data'][x:y]),y-x)
