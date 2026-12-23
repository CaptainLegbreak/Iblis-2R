from atom import *
from j1 import GU,stor
from k1 import INFOS,NOAL,STR
v='140C0E460'
CT=f"String_{v}() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) {{ aBuffer[0] = 0; }}"
def build(sett,na1,na2,loop,size,body):
    m=(NOAL if na1 else "    ")+f"bool sub_0000000140C45CE0(const Request_140C45CE0* pRequest, Text_140C45CE0* pName, Guard_140C44300* pGuard);   // 0x0000000140C45CE0\n"
    st=f'''struct Request_140C45CE0;
struct Text_140C45CE0;
struct Store_{v}
{{
    int sub_0000000140C490F0(const Text_{v}* pName, Infos_{v}* pInfos);   // 0x0000000140C490F0
    // iblis: differs this caller tests the result, which the other caller leaves alone
{m}}};
'''
    msg=f'''struct UnknownFields_{v}
{{
    void* pFields;                          // 0x00

    UnknownFields_{v}() : pFields(nullptr) {{}}
    ~UnknownFields_{v}();   // 0x0000000140A7CCF0
}};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
struct Message_00000001411765B0
{{
{'' if not na2 else '    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.'+chr(10)}    {'__declspec(noalias) ' if na2 else ''}void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
}};
// A generated protobuf message with three numbers.
struct Id_{v}
{{
    const void* pVtbl;                      // 0x00
    UnknownFields_{v} tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18  the id, the kind and the limit

    __forceinline Id_{v}(const Id_{v}& from) : pVtbl(g_00000001417CBF80), nCachedSize(0)
    {{
        {sett}
        ((Message_00000001411765B0*)this)->MergeFrom((const Message_00000001411765B0&)from);
    }}
    __forceinline ~Id_{v}() {{ pVtbl = g_00000001417CBF80; }}
}};
'''
    names=f'''struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Vector_140C10050
{{
    void Reserve(unsigned long long nRequired);   // 0x0000000140C10050
}};
struct Text_{v}
{{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
}};
// A list of names.
struct Names_{v}
{{
    String_{v}* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Add(const char* pText, unsigned long long nLength)
    {{
        if (nSize == nCapacity)
            ((Vector_140C10050*)this)->Reserve(nCapacity + 1);
        sub_000000014005CDA0((String_140035890*)&pData[nSize], pText, nLength);
        ++nSize;
    }}
}};
'''
    return '#include <atomic>\n#include <string.h>\n'+IMPORTS+GU+STR(v,CT)+msg+INFOS(v,f"Id_{v}").replace(f"struct Text_{v};\n","")+names+st+stor(v,0)+f'''
// Lists the names of the characters that a BattleTag stands for, at most twenty. A full tag that nothing is known of
// is listed itself.
// 0x0000000140C0E460
void sub_0000000140C0E460(AccountStorage_{v}* pThis, const Text_{v}* pBattleTag, Names_{v}* pNames)
{{
    if (pThis->IsReady())
    {{
        Infos_{v} tInfos;
        const int nResult = pThis->pSession->tStore.sub_0000000140C490F0(pBattleTag, &tInfos);
        {size}
        if (nResult == 2 && nCount == 0)
        {{
            pNames->Add(pBattleTag->pData, pBattleTag->nSize);
        }}
        else
        {{
            {loop}
            {{
                {body}
                Guard_140C44300 tGuard(0);
                if (pThis->pSession->tStore.sub_0000000140C45CE0((const Request_140C45CE0*)&tId, (Text_140C45CE0*)&tName, &tGuard))
                {{
                    tGuard.Unlock();
                    pNames->Add(tName.pData, tName.nSize);
                }}
            }}
        }}
    }}
}}
'''
Z="memset(&nHasBits, 0, sizeof(nHasBits));"
S1="aFields[0] = 0; aFields[1] = 0; aFields[2] = 0; "+Z
S2=Z+" memset(aFields, 0, sizeof(aFields));"
S3=Z+" aFields[0] = 0; aFields[1] = 0; aFields[2] = 0;"
SZ="const unsigned long long nCount = tInfos.nCount;"
B=f"Id_{v} tId(tInfos.pData[i]);\n                String_{v} tName;"
L1="for (int i = 0; i < nCount && i < 20u; ++i)"
n=0
for a,sett in enumerate((S1,S2,S3)):
    for na in(0,1):
        for l,loop in enumerate((L1,"for (int i = 0; (unsigned long long)i < nCount; ++i)")):
            b=B
            if l==1: b="if ((unsigned int)i >= 20)\n                    break;\n                "+B
            w(v,f'a{a}{na}{l}',build(sett,1,na,loop,SZ,b))
