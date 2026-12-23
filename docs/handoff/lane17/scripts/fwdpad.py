"""fwdpad.py LO HI: functions with a padded block that is reached by fall-through and forward jumps only (no loop head)"""
import sys,os
exec(open('/home/user/s/sites.py').read().split("t=int(sys.argv[1]")[0])
os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'tools')
from common import *
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
for k,v in sorted(functions().items()):
    f=int(k,16); z=v['size']
    if not lo<=f<hi or z<60 or z>3000: continue
    b=d[off(f):off(f)+z]
    if b'\x0f\x1f' not in b and b'\x66\x90' not in b and b'\x90' not in b: continue
    L=list(md.disasm(b,f)); tb=set(); 
    for i in L:
        if i.mnemonic[0]=='j' and i.op_str.startswith('0x'):
            t=int(i.op_str,16)
            if t<=i.address: tb.add(t)
    for n in range(1,len(L)-1):
        if L[n].mnemonic=='nop' and L[n+1].mnemonic!='nop' and L[n+1].address%16==0 and L[n+1].address not in tb and L[n-1].mnemonic not in ('jmp','ret','int3','nop'):
            q=[x for x in ('matched','submitted','attempted') if os.path.isdir('queue/%s/%X'%(x,f))]
            print('%X +%x %s | %s | %s'%(f,L[n+1].address-f,q,L[n-1].mnemonic+' '+L[n-1].op_str,L[n+1].mnemonic+' '+L[n+1].op_str))
