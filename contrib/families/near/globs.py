import sys;sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from img import dis
import json,re
F={int(f[0],16):f[1] for f in json.load(open('build/functions.json'))['functions']}
for a in sys.argv[1:]:
    v=int(a,16);o=[]
    for i in dis(v,F[v]):
        m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str)
        if m: o.append('%x:%s %X'%(i.address-v,i.mnemonic,i.address+i.size+(1 if m[1]=='+' else -1)*int(m[2],16)))
    print(a,o)
