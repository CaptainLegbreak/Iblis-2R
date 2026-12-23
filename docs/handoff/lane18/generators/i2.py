from atom import *
import itertools
v='140C0D4A0'
s=open(f'{W}{v}/a3.cpp').read()
s=s.replace("    char unk0x000[0x120];","    unsigned long long unk0x000[0x120 / 8];")
I="String_140C0D4A0() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) { aBuffer[0] = 0; }"; assert I in s
N="String_140C0D4A0() "
C=[I,N+"{ pData = aBuffer; nSize = 0; nCapacity = 15; bLocal = 1; aBuffer[0] = 0; }",
N+": pData(aBuffer), nCapacity(15), bLocal(1) { SetSize(0); }\n    void SetSize(unsigned long long n) { nSize = n; pData[n] = 0; }",
N+": pData(aBuffer), nSize(0) { nCapacity = 15; bLocal = 1; pData[0] = 0; }",
N+": pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) { pData[0] = 0; }",
N+": nSize(0), nCapacity(15), bLocal(1) { pData = aBuffer; pData[0] = 0; }"]
A="    if (pThis->pSession->tStore.sub_0000000140C48110(pThis->tHolder.Get(), &tInfo))\n"; assert A in s
B=[A,"    Session_140C0D4A0* pSession = pThis->pSession;\n"+A.replace("pThis->pSession->","pSession->"),"    Store_140C0D4A0& tStore = pThis->pSession->tStore;\n"+A.replace("pThis->pSession->","")]
T="    Info_140C0D4A0 tInfo;\n"
for i,j in itertools.product(range(6),range(3)):
    t=s.replace(I,C[i])
    w(v,f'b{i}{j}',t.replace(A,B[j]))
    if j: w(v,f'c{i}{j}',t.replace(T+A,B[j].split(";\n")[0]+";\n"+T+B[j].split(";\n")[1]))
