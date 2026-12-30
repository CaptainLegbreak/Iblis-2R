# lk.py locked OFF [SIZE] : locked instructions / xchg with a memory operand at displacement OFF (with a base register), or, with an address, at that global
import sys,json,re,pickle,os
sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import capstone
P='/home/claude/locked.pkl'; F=[(int(r[0],16),r[1]) for r in json.load(open('/tmp/boardrepo/build/functions.json'))['functions']]
if not os.path.exists(P):
    img=Image(settings()['image']); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); out=[]
    for f,n in F:
        code=img.read(f-BASE,n)
        if b'\xf0' not in code and b'\x87' not in code and b'\x86' not in code: continue
        for i in md.disasm(code,f):
            if i.mnemonic.startswith('lock') or (i.mnemonic=='xchg' and '[' in i.op_str):
                g=None; m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str)
                if m: g=i.address+i.size+int(m.group(2),16)*(1 if m.group(1)=='+' else -1)
                out.append((f,i.address,i.mnemonic,i.op_str,g))
    pickle.dump(out,open(P,'wb'))
L=pickle.load(open(P,'rb')); q=int(sys.argv[1],16); sz=sys.argv[2] if len(sys.argv)>2 else ''
r=[x for x in L if (x[4]==q if q>0x140000000 else re.search(r'\[r\w+ \+ (?:r\w+(?:\*\d)? \+ )?%s\]'%(hex(q) if q>9 else q),x[3]))]
r=[x for x in r if sz in x[3]]
print(hex(q),sz,len(r)); [print('  f %x at %x %s %s'%x[:4]) for x in r[:40]]
