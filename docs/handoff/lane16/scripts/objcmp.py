import sys,re,subprocess,difflib,json,struct
from capstone import *
R='/home/claude/iblis-2r/'
_d=open('/root/img-filled/d2r95032.pe','rb').read()
def _off(va):
    d=_d;pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];opt=struct.unpack_from('<H',d,pe+20)[0]
    rva=va-0x140000000
    for i in range(n):
        vs,sva,rs,ro=struct.unpack_from('<IIII',d,pe+24+opt+40*i+8)
        if sva<=rva<sva+vs: return ro+rva-sva
_sz=None
def size(va):
    global _sz
    if _sz is None: _sz={int(f[0],16):f[1] for f in json.load(open(R+'build/functions.json'))['functions']}
    return _sz[int(va,16)]
def img(va):
    o=_off(int(va,16)); return [(i.address,(i.mnemonic+' '+i.op_str).strip()) for i in Cs(CS_ARCH_X86,CS_MODE_64).disasm(_d[o:o+size(va)],0)]
def obj(va,path,n):
    out=subprocess.run(['python3','/root/scripts/dis_obj.py',path],capture_output=True,text=True).stdout
    b=[x for x in ('\n'+out).split('\n== ') if va in x.split('\n')[0]]
    if not b: return []
    b.sort(key=lambda x:abs(x.count('\n')-n))
    return [(int(l[:4],16),l[6:].split(';')[0].strip(),l.split(';')[1].strip() if ';' in l else '') for l in b[0].split('\n')[1:] if l.strip()]
def norm(s):
    s=re.sub(r'rip [+-] 0x[0-9a-f]+|\brip(?=\])','rip+X',s)
    m=re.match(r'(j\w+|call) (0x[0-9a-f]+|\d+)$',s)
    if m: return m.group(1)+(' L' if m.group(1)!='call' else ' X')
    return s
def dist(va,path,I=None):
    I=I or img(va); O=obj(va,path,len(I)); A=[norm(x[1]) for x in I];B=[norm(x[1]) for x in O]
    d=0
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes():
        if t!='equal': d+=max(i2-i1,j2-j1)
    return d
