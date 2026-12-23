import json,re,sys,struct,collections
from capstone import Cs,CS_ARCH_X86,CS_MODE_64
from multiprocessing import Pool
fs=json.load(open('build/functions.json')); reg=json.load(open('build/registry.json'))
data=open('/root/img-filled/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',data,0x3c)[0];nsec=struct.unpack_from('<H',data,pe+6)[0];opt=struct.unpack_from('<H',data,pe+20)[0]
secs=[struct.unpack_from('<IIII',data,pe+24+opt+40*i+8) for i in range(nsec)]
def off(rva):
    for vs,sva,rs,ro in secs:
        if sva<=rva<sva+vs: return ro+rva-sva
F=[f for f in next(v for k,v in fs.items() if isinstance(v,list) and len(v)>1000)]
md=Cs(CS_ARCH_X86,CS_MODE_64)
def job(f):
    va=f[0] if isinstance(f[0],int) else int(f[0],16); n=f[1]; st=f[2] if len(f)>2 else None
    if n<60 or n>1500: return
    L=[(i.mnemonic,i.op_str) for i in md.disasm(data[off(va-0x140000000):][:n] if 0 else data[off(va-0x140000000):off(va-0x140000000)+n],va)]
    c=0
    for a,b,d in zip(L,L[1:],L[2:]):
        if a[0]=='mov' and b[0]=='add' and d[0]=='mov':
            m=re.match(r'(r\w+), (qword ptr \[r[sb]p [+-] 0x\w+\])$',a[1])
            if m and re.match(re.escape(m[1])+r', (0x\w+|\d+)$',b[1]) and d[1]==m[2]+', '+m[1]: c+=1
    if c: return va,n,st,c
if __name__=='__main__':
    print(F[:2],len(F))
    with Pool(4) as p: R=[r for r in p.imap(job,F,chunksize=500) if r]
    json.dump(R,open('/tmp/scanmem.json','w'))
    print(len(R),collections.Counter(r[2] for r in R)); 
    print([hex(r[0]) for r in R if r[2] not in(0,'missing',None) and r[3]>=2][:60])
