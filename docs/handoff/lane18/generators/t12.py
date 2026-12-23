from atom import w,W
import itertools
v='140C39250'
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
Q="{ nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }"
SV=[Q,": pData(aBuffer), nSize(0), nCapacity(0x800000000000000F) { pData[0] = 0; }","{ pData = aBuffer; nCapacity = 0x800000000000000F; nSize = 0; pData[0] = 0; }","{ pData = aBuffer; nCapacity = 0x800000000000000F; nSize = 0; aBuffer[0] = 0; }","{ pData = aBuffer; nSize = 0; nCapacity = 0x800000000000000F; pData[0] = 0; }"]
V0="Vector_1410F4210 tLast;                 // 0x440"
n=0
for b in("d02","d04","d10","d12","d16"):
    s=open(f'{W}{v}/{b}.cpp').read()
    for (i,q),k in itertools.product(enumerate(SV),range(3)):
        t=rep(s,Q,q)
        if k==1: t=rep(t,V0,"void* a440[3] = {};                     // 0x440")
        if k==2: t=rep(t,V0,"struct Last { void* p00; void* p08; void* p10; Last() { p00 = nullptr; p08 = nullptr; p10 = nullptr; } } tLast;   // 0x440")
        w(v,f'e{b[1:]}{i}{k}',t)
