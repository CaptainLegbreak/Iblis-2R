# sd.py VA [-a]: side by side diff image vs work/VA/candidate.obj target function
import sys,re,subprocess,difflib,json
va=sys.argv[1].upper().replace('0X',''); va=va.lstrip('0') if len(va)>9 else va
full='-a' in sys.argv
R='/home/claude/iblis-2r/'
import struct
from capstone import *
fs=json.load(open(R+'build/functions.json'))['functions']
size=[f[1] for f in fs if int(f[0],16)==int(va,16)][0]
d=open('/root/img-filled/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];opt=struct.unpack_from('<H',d,pe+20)[0]
rva=int(va,16)-0x140000000
for i in range(n):
    vs,sva,rs,ro=struct.unpack_from('<IIII',d,pe+24+opt+40*i+8)
    if sva<=rva<sva+vs: off=ro+rva-sva
md=Cs(CS_ARCH_X86,CS_MODE_64)
img=[(i.address,i.mnemonic+' '+i.op_str) for i in md.disasm(d[off:off+size],0)]
out=subprocess.run(['python3','/root/scripts/dis_obj.py',R+'work/%s/candidate.obj'%va],capture_output=True,text=True).stdout
blocks=out.split('\n== ')
b=[x for x in blocks if va in x.split('\n')[0]]
b.sort(key=lambda x:abs(x.count('\n')-len(img)))
obj=[]
for l in b[0].split('\n')[1:]:
    if l.strip(): obj.append((int(l[:4],16),l[6:].split(';')[0].strip(),l.split(';')[1].strip() if ';' in l else ''))
def norm(s,a):
    s=re.sub(r'rip [+-] 0x[0-9a-f]+','rip+X',s)
    s=re.sub(r'\[rip\]','[rip+X]',s)
    m=re.match(r'(j\w+|call) (0x[0-9a-f]+|\d+)$',s)
    if m: return m.group(1)+(' L' if m.group(1)!='call' else ' X')
    return s
A=[norm(s,a) for a,s in img];B=[norm(s,a) for a,s,_ in obj]
sm=difflib.SequenceMatcher(None,A,B,autojunk=False)
print('image',size,'ours',obj[-1][0] if obj else 0,'syms',b[0].split('\n')[0][:80])
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag=='equal':
        if full or (i2-i1)<=4:
            for k in range(i2-i1): print('   %03X %-46s %03X %s'%(img[i1+k][0],img[i1+k][1],obj[j1+k][0],obj[j1+k][2][:50]))
        else: print('   ... %d equal ... to %03X/%03X'%(i2-i1,img[i2-1][0],obj[j2-1][0]))
    else:
        for k in range(max(i2-i1,j2-j1)):
            l='%03X %-46s'%img[i1+k] if i1+k<i2 else ' '*50
            r='%03X %-40s %s'%obj[j1+k] if j1+k<j2 else ''
            print(' ! '+l+' '+r)
