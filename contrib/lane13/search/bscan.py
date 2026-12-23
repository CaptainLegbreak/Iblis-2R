# bscan.py REGEX(hex with .. wildcards or python bytes regex) : solved functions whose bytes match
import sys,re,os
sys.path[:0]=['/home/claude/iblis-2r/tools','/home/claude/iblis-2r/contrib/families/near']
os.chdir('/home/claude/iblis-2r')
from img import rd
from common import functions
import json
rx=re.compile(eval("b'"+sys.argv[1]+"'"),re.S)
F=json.load(open('build/functions.json'))['functions']
n=0
for f in F:
    va=f[0]; v=va[-9:] if isinstance(va,str) else '%09X'%va
    q=[x for x in('matched','submitted') if os.path.isdir(f'queue/{x}/{v}')]
    if not q and '-a' not in sys.argv: continue
    b=bytes(rd(int(v,16),f[1] if isinstance(f[1],int) else int(f[1],0)))
    m=rx.search(b)
    if m: print(v,len(b),hex(m.start()),q); n+=1
    if n>25: break
