# strs.py VA... : string literals a function loads
import os,sys,re,json; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from img import rd,dis
F={int(e[0],16):e[1] for e in json.load(open('build/functions.json'))['functions']}
for v in sys.argv[1:]:
    a=int(v,16)
    for i in dis(a,F[a]):
        m=re.search(r'rip ([+-]) (0x\w+)',i.op_str)
        if i.mnemonic=='lea' and m:
            b=i.address+i.size+(1 if m[1]=='+' else -1)*int(m[2],16)
            try: s=rd(b,300).split(b'\0')[0]
            except Exception: continue
            if len(s)>5 and all(31<c<127 for c in s): print(v,hex(i.address-a),s.decode())
