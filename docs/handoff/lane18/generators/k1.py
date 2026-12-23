from atom import *
import itertools
from j1 import GU,stor
v='140C0E000'
STR=lambda v,ctor:f'''struct IAllocator_415AEB00
{{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
}};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_{v}
{{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    {ctor}
    ~String_{v}()
    {{
        if (!bLocal)
        {{
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }}
    }}
}};
'''
NOAL="    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.\n    __declspec(noalias) "
def INFOS(v,el): return f'''struct Text_{v};
struct Array_140C0A610;
void sub_0000000140C0A610(Array_140C0A610* pArray);   // 0x0000000140C0A610
// The accounts that a name stands for.
struct Infos_{v}
{{
    {el}* pData;                          // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Infos_{v}() : pData(nullptr), nCount(0), nCapacity(0) {{}}
    ~Infos_{v}() {{ sub_0000000140C0A610((Array_140C0A610*)this); }}
}};
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
'''
STORE=lambda v,m:f'''struct Store_{v}
{{
    int sub_0000000140C490F0(const Text_{v}* pName, Infos_{v}* pInfos);   // 0x0000000140C490F0
    // iblis: differs this caller tests the result, which the other caller leaves alone
{m}}};
'''
LOG='''sub_0000000140BD1C10("\\"AccountStorage\\"", 4, "<>", 0, nResult == 2 ? "Ambiguous BattleTag!?!  This should be impossible." : "Must pass in a fully resolved BattleTag into GetCharacterNameFromBattleTag.");'''
if __name__=='__main__':
    CT=[f"String_{v}() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) {{ aBuffer[0] = 0; }}",f"String_{v}() : pData(aBuffer), nCapacity(15), bLocal(1) {{ SetSize(0); }}\n    void SetSize(unsigned long long n) {{ nSize = n; pData[n] = 0; }}"]
    for c,ct in enumerate(CT):
      for na in(0,1):
        m=(NOAL if na else "    ")+f"bool sub_0000000140C46120(const Request_{v}* pRequest, String_{v}* pText, Guard_140C44300* pGuard);   // 0x0000000140C46120\n"
        h='#include <atomic>\n'+IMPORTS+GU+STR(v,ct)+f"void sub_0000000140069E00(String_{v}* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00\n"+f"struct Request_{v};\n"+INFOS(v,f"Request_{v}")+STORE(v,m)+stor(v,0)
        for o,(a,b) in enumerate((("Guard_140C44300 tGuard(0);",f"String_{v} tText;"),(f"String_{v} tText;","Guard_140C44300 tGuard(0);"))):
            s=h+f'''
// Gets the name of the character that a full BattleTag plays with. Says whether there was one.
// 0x0000000140C0E000
bool sub_0000000140C0E000(AccountStorage_{v}* pThis, const Text_{v}* pBattleTag, String_{v}* pName)
{{
    bool bFound = false;
    if (pThis->IsReady())
    {{
        Infos_{v} tInfos;
        const int nResult = pThis->pSession->tStore.sub_0000000140C490F0(pBattleTag, &tInfos);
        if (tInfos.nCount == 1)
        {{
            {a}
            {b}
            if (pThis->pSession->tStore.sub_0000000140C46120(tInfos.pData, &tText, &tGuard))
            {{
                tGuard.Unlock();
                sub_0000000140069E00(pName, tText.pData, tText.nSize);
                bFound = pName->nSize > 0;
            }}
        }}
        else
        {{
            {LOG}
        }}
    }}
    return bFound;
}}
'''
            w(v,f'a{c}{na}{o}',s)
