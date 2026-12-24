from atom import *
from j1 import GU,stor
from k1 import INFOS,NOAL
v='140B93570'
B='"Ambiguous BattleTag!?!  This should be impossible."'; A='"Must pass in a fully resolved BattleTag into GetCharacterNameFromBattleTag."'
L=lambda x:f'''sub_0000000140B57020("\\"AccountStorage\\"", 4, "<>", 0, {x});'''
for na in(0,1):
  m=(NOAL if na else "    ")+f"Optional_140BD6260 sub_0000000140BCAE90(const Request_{v}* pRequest, Guard_140BC8ED0* pGuard);   // 0x0000000140BCAE90\n"
  h='#include <atomic>\n'+IMPORTS+GU+f'''inline void* operator new(unsigned long long, void* p) {{ return p; }}
struct Object_140B94DF0
{{
    char unk0x000[0xDA8];

    Object_140B94DF0(Object_140B94DF0&& tOther);   // 0x0000000140B94DF0
}};
struct Record_140B905F0
{{
    ~Record_140B905F0();   // 0x0000000140B905F0
}};
// A record that may be missing.
struct Optional_140BD6260
{{
    alignas(8) char tValue[0xDA8];          // 0x000
    bool bHasValue;                         // 0xDA8

    Optional_140BD6260() : bHasValue(false) {{}}
    Optional_140BD6260(Optional_140BD6260&& tOther) : bHasValue(tOther.bHasValue)
    {{
        if (bHasValue)
            new (tValue) Object_140B94DF0(static_cast<Object_140B94DF0&&>(*(Object_140B94DF0*)tOther.tValue));
    }}
    ~Optional_140BD6260()
    {{
        if (bHasValue)
            ((Record_140B905F0*)tValue)->~Record_140B905F0();
        bHasValue = false;
    }}
}};
struct Request_{v};
'''+INFOS(v,f"Request_{v}")+f'''struct Store_{v}
{{
    int sub_0000000140BCDCC0(const Text_{v}* pName, Infos_{v}* pInfos);   // 0x0000000140BCDCC0
    // iblis: differs this caller tests the result, which the other caller leaves alone
{m}}};
'''+stor(v,0)
  h=h.replace("    bool IsReady() const",f"    Optional_140BD6260 sub_0000000140B93570(const Text_{v}* pBattleTag);\n\n    bool IsReady() const")
  for o,call in enumerate((f"Optional_140BD6260 tRecord = pSession->tStore.sub_0000000140BCAE90(tInfos.pData, &tGuard);\n            if (tRecord.bHasValue)\n                return tRecord;",f"Optional_140BD6260 tRecord(pSession->tStore.sub_0000000140BCAE90(tInfos.pData, &tGuard));\n            if (tRecord.bHasValue)\n                return static_cast<Optional_140BD6260&&>(tRecord);")):
   for e,early in enumerate((0,1)):
    s=h+f'''
// Gets the record of the account that a full BattleTag stands for, when there is one.
// 0x0000000140B93570
Optional_140BD6260 AccountStorage_{v}::sub_0000000140B93570(const Text_{v}* pBattleTag)
{{
    if (IsReady())
    {{
        Infos_{v} tInfos;
        const int nResult = pSession->tStore.sub_0000000140BCDCC0(pBattleTag, &tInfos);
        if (tInfos.nCount == 1)
        {{
            Guard_140BC8ED0 tGuard(0);
            {call}
        }}
        else
        {{
            if (nResult != 2)
                {L(A)}
            else
                {L(B)}
        }}
    }}
    return Optional_140BD6260();
}}
'''
    w(v,f'a{na}{o}{e}',s)
