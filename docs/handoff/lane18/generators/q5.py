from atom import w,W
import re
def rep(s,a,b,c=-1):
    assert a in s,a[:80]
    return s.replace(a,b,c)
v='1410E9350'; s=open(f'{W}{v}/nb.cpp').read()
A='''        const unsigned long long nReceived = pRequest->tStream.pEnd - pRequest->tStream.pBegin;
        if (nReceived > pRequest->tStream.nSize)
        {
            pRequest->tStream.pData[nReceived] = 0;
            pRequest->tStream.nSize = nReceived;
        }
'''
F='''    char* pData;                            // 0x50
    unsigned long long nSize;               // 0x58
'''
n=0
def out(t):
    global n
    w(v,f'a{n}',t); n+=1
M=lambda body,ret='void': F+f'''
    __forceinline {ret} Update()
    {{
{body}    }}
'''
B1='''        const unsigned long long nReceived = pEnd - pBegin;
        if (nReceived > nSize)
        {
            pData[nReceived] = 0;
            nSize = nReceived;
        }
'''
out(rep(rep(s,F,M(B1)),A,'        pRequest->tStream.Update();\n'))
S='''struct String2_1410E9350
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline void SetSize(unsigned long long n) { pData[n] = 0; nSize = n; }
    __forceinline unsigned long long Size() const { return nSize; }
    __forceinline const char* Data() const { return pData; }
};
struct Stream_1410E9350
'''
def st(x): return rep(rep(x,'struct Stream_1410E9350\n',S,1),F,'    String2_1410E9350 tText;                // 0x50\n')
U='''        const unsigned long long nReceived = pRequest->tStream.pEnd - pRequest->tStream.pBegin;
        if (nReceived > pRequest->tStream.tText.Size())
            pRequest->tStream.tText.SetSize(nReceived);
'''
t=st(s); C='pRequest->tStream.pData, pRequest->tStream.nSize'
out(rep(rep(t,A,U),C,'pRequest->tStream.tText.Data(), pRequest->tStream.tText.Size()'))
out(rep(rep(t,A,'        String2_1410E9350& tText = pRequest->tStream.tText;\n        const unsigned long long nReceived = pRequest->tStream.pEnd - pRequest->tStream.pBegin;\n        if (tText.Size() < nReceived)\n            tText.SetSize(nReceived);\n'),C,'tText.Data(), tText.Size()'))
# view passed through an inline save function
SV='''__forceinline bool Save_1410E9350(const char* szPath, const String2_1410E9350& tText) { return sub_0000000141133600(szPath, tText.pData, tText.nSize); }

'''
k=t.index('// iblis: differs the callers')
t2=t[:k]+SV+t[k:]
out(rep(rep(t2,A,U),f'sub_0000000141133600(pRequest->pPath, {C})','Save_1410E9350(pRequest->pPath, pRequest->tStream.tText)'))
SR=S.replace('SetSize(unsigned long long n) { pData[n] = 0; nSize = n; }','SetSize(unsigned long long n) { nSize = n; pData[nSize] = 0; }')
out(rep(rep(s.replace('struct Stream_1410E9350\n',SR,1).replace(F,'    String2_1410E9350 tText;                // 0x50\n'),A,U),C,'pRequest->tStream.tText.Data(), pRequest->tStream.tText.Size()'))
# returned reference to the string
M2='''    String2_1410E9350 tText;                // 0x50

    __forceinline const String2_1410E9350& Text()
    {
        const unsigned long long nReceived = pEnd - pBegin;
        if (nReceived > tText.nSize)
            tText.SetSize(nReceived);
        return tText;
    }
'''
t3=rep(rep(s,'struct Stream_1410E9350\n',S,1),F,M2)
k=t3.index('// iblis: differs the callers'); t3=t3[:k]+SV+t3[k:]
out(rep(rep(t3,A,''),f'sub_0000000141133600(pRequest->pPath, {C})','Save_1410E9350(pRequest->pPath, pRequest->tStream.Text())'))
out(rep(rep(rep(t3,A,''),f'sub_0000000141133600(pRequest->pPath, {C})','Save_1410E9350(pRequest->pPath, pRequest->tStream.Text())'),'const String2_1410E9350& tText)','String2_1410E9350 tText)').replace('const String2_1410E9350& Text()','String2_1410E9350 Text()'))
