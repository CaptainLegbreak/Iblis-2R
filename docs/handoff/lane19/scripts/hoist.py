import sys,re,os
sys.path.insert(0,'/home/claude/s')
import capstone, struct
d=open('/home/claude/image/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rva(f):
    for vs,va,rs,rp in S:
        if rp<=f<rp+rs: return f-rp+va
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
M=set(os.listdir('/home/claude/iblis-2r/queue/matched'))
import json
pat=b'\xc5\x90\xc6\x6a'; i=0; hits=[]
while True:
    i=d.find(pat,i+1)
    if i<0: break
    ins=list(md.disasm(d[i+4:i+44],0))[:4]
    m=[x.mnemonic for x in ins]
    for k,x in enumerate(m[:4]):
        if x in('add','lea','call','ret','sub'): break
        if x[0]=='j':
            hits.append((rva(i),[y.mnemonic+' '+y.op_str for y in ins])); break
# function starts
import bisect
ks=sorted(int(x,16) for x in M if re.fullmatch('[0-9A-F]+',x))
pd=None
for vs,va,rs,rp in S:
    pass
opt=pe+24; ex=struct.unpack_from('<II',d,opt+112+8*3)
def foff(r):
    for vs,va,rs,rp in S:
        if va<=r<va+rs: return r-va+rp
b=foff(ex[0]); R=[]
for j in range(ex[1]//12): R.append(struct.unpack_from('<III',d,b+12*j))
R.sort(); st=[r[0] for r in R]
def root(j):
    r=R[j]; u=foff(r[2]); f=d[u]>>3
    if f&4:
        c=d[u+2]; c+=c&1; return struct.unpack_from('<I',d,u+4+2*c)[0]
    return r[0]
for h,t in hits:
    j=bisect.bisect(st,h)-1; a=root(j); a2=a
    for _ in range(3):
        k=bisect.bisect(st,a2)-1; a2=root(k)
    v='%X'%(0x140000000+a2); print('MATCHED' if v in M else '-',v,'%X'%h,t)
