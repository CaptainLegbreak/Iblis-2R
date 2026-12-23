# dis.py VA obj : disassemble our object
import where
import sys; from common import *
import capstone
va=int(sys.argv[1],16); f=sys.argv[2][:-4]
obj=Obj(f+'.obj'); defs,_=markers(f+'.cpp'); nm=[a for a,v in defs.items() if v==va][0]
g=[s for s in obj.symbols.values() if s['type']==0x20 and s['sec']>0 and undecorate_base(s['name']).split('::')[-1]==nm.split('::')[-1]][0]
d=obj.sections[g['sec']-1]['data'][g['value']:]
for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(d,0): print('%x %s %s'%(i.address,i.mnemonic,i.op_str.replace(' ptr','')))
