"""gapscan.py: open functions that open a gap in a growing array: returns three pointers, calls grow or allocates."""
import sys,json,re
sys.path.insert(0,'/home/user/s'); sys.path.insert(0,'/home/claude/iblis-2r/tools')
import os; os.chdir('/home/claude/iblis-2r')
import fam
from common import *
F=functions(); import glob
done={os.path.basename(p) for p in glob.glob('queue/matched/*')}
for k,f in F.items():
    va=int(k,16) if isinstance(k,str) else k
    if not 200<f['size']<1500 or ('%X'%va) in done: continue
    t=fam.dis(va,140); s=' ; '.join(t)
    if re.search(r'lea rdx, \[r\w+ \+ 1\]|lea r\w+, \[r\w+ \+ r\w+\]',s) and '0x7fffffffffffffff' in s and re.search(r'mov r1?\w+, r8',s) and re.search(r'mov r1?\w+, rdx',s) and re.search(r'mov qword ptr \[rcx \+ 8\], r',s) and s.count('sub r'):
        print('%X'%va,f['size'],f.get('state',f.get('status','')))
