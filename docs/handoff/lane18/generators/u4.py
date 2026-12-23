from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(W+'1400FD190/a1.cpp').read()
s=rep(s,"    unsigned int nH;            // 0x0D\n","    unsigned int nH;            // 0x0D\n\n    Header_1400FD0B0() {}\n")
d=[l for l in s.splitlines() if l.startswith("inline int Delta")][0]
D=[d,"inline short Delta(unsigned int n) { short d = (short)(n - 0x100); if (n <= 0x80) d = (short)n; return d; }",
"inline short Delta(unsigned char n) { return n > 0x80 ? (short)(n - 0x100) : (short)n; }",
"inline short Delta(unsigned char n) { return n <= 0x80 ? (short)n : (short)(n - 0x100); }",
"inline unsigned short Delta(unsigned char n) { unsigned short d = n; if (n > 0x80) d -= 0x100; return d; }",
"inline unsigned short Delta(unsigned char n) { unsigned short d = n - 0x100; if (n <= 0x80) d = n; return d; }",
"inline int Delta(unsigned char n) { if (n > 0x80) return n - 0x100; return n; }"]
FA="(unsigned short)(tHeader.nD + Delta(tHeader.nF)), (unsigned short)(tHeader.nE + Delta(tHeader.nG))"
n=0
for a,b in itertools.product(D,range(3)):
    t=s.replace(d,a)
    if b==1: t=t.replace(FA,"(unsigned short)(Delta(tHeader.nF) + tHeader.nD), (unsigned short)(Delta(tHeader.nG) + tHeader.nE)")
    if b==2: t=t.replace(d.split("Delta")[0],d.split("Delta")[0]).replace(FA,"Add(tHeader.nD, tHeader.nF), Add(tHeader.nE, tHeader.nG)").replace("// Reads the packet","inline unsigned short Add(unsigned short nBase, unsigned char n) { return nBase + Delta(n); }\n// Reads the packet")
    w('1400FD190',f'c{n:02d}',t); n+=1
