import sys; sys.path.insert(0,'/root')
from sd import *
for v in sys.argv[1:]:
    va=int(v,16); s=F[va_key(v)]['size']; print('##',v)
    for i in md.disasm(img.read(va-0x140000000,s),va):
        m=re.search(r'rip ([+-]) 0x([0-9a-f]+)',i.op_str)
        if m and i.mnemonic=='lea':
            t=i.address+i.size+int(m.group(2),16)*(1 if m.group(1)=='+' else -1)
            if t<0x1415DC000: print('+%x code %x'%(i.address-va,t)); continue
            b=img.read(t-0x140000000,300).split(b'\0')[0]; print('+%x %x %r'%(i.address-va,t,b.decode('latin1')))
