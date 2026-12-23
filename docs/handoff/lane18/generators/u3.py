from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(W+'1400FD190/a1.cpp').read()
d=[l for l in s.splitlines() if l.startswith("inline int Delta")][0]
FA="(unsigned short)(tHeader.nD + Delta(tHeader.nF)), (unsigned short)(tHeader.nE + Delta(tHeader.nG))"
D=["inline short Delta(unsigned int n) { short n1 = (short)n; return n > 0x80 ? n1 - 0x100 : n1; }",
"inline unsigned short Delta(unsigned short n) { return n > 0x80 ? n - 0x100 : n; }",
"inline short Delta(short n) { return n > 0x80 ? n - 0x100 : n; }",
"inline unsigned short Delta(unsigned int n) { unsigned short n1 = (unsigned short)n; if (n > 0x80) n1 -= 0x100; return n1; }",
"inline short Delta(unsigned int n) { return n <= 0x80 ? (short)n : (short)((short)n - 0x100); }"]
F=[FA,"nX, nY","nX2, nY2"]
P="    sub_00000001400CA530("
n=0
for a,b in itertools.product(D,range(4)):
    t=s.replace(d,a)
    if b==1: t=rep(t,P,"    unsigned short nX = tHeader.nD + Delta(tHeader.nF);\n    unsigned short nY = tHeader.nE + Delta(tHeader.nG);\n"+P).replace(FA,"nX, nY")
    if b==2: t=rep(t,P,"    unsigned short nY = Delta(tHeader.nG) + tHeader.nE;\n    unsigned short nX = Delta(tHeader.nF) + tHeader.nD;\n"+P).replace(FA,"nX, nY")
    if b==3: t=t.replace(FA,"(unsigned short)(Delta(tHeader.nF) + tHeader.nD), (unsigned short)(Delta(tHeader.nG) + tHeader.nE)")
    # no cookie
    t=t.replace("#pragma pack(push, 1)\nstruct Header_1400FD0B0","#pragma pack(push, 1)\nstruct Header_1400FD0B0")
    w('1400FD190',f'b{n:02d}',"// iblis: gs-\n"+t if 0 else t); n+=1
