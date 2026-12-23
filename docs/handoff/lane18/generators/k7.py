from atom import *
v='140C0E460'
s=open(f'{W}{v}/c00.cpp').read()
I="String_140C0E460() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) { aBuffer[0] = 0; }"; assert I in s
N="String_140C0E460() "
C=[N+": pData(aBuffer), nCapacity(15), bLocal(1) { SetSize(0); }\n    void SetSize(unsigned long long n) { nSize = n; pData[n] = 0; }",
N+": pData(aBuffer), nSize(0) { nCapacity = 15; bLocal = 1; pData[0] = 0; }",
N+": nSize(0), nCapacity(15), bLocal(1) { pData = aBuffer; pData[0] = 0; }",
N+"{ nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; aBuffer[0] = 0; }",
N+"{ nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0; }",
N+": pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) { pData[0] = 0; }"]
for k,c in enumerate(C): w(v,f'e{k}',s.replace(I,c))
