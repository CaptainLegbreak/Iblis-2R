from atom import *
from j1 import GU,stor
from k1 import INFOS,NOAL
v='140C0E230'
B='"Ambiguous BattleTag!?!  This should be impossible."'; A='"Must pass in a fully resolved BattleTag into GetCharacterNameFromBattleTag."'
L=lambda x:f'''sub_0000000140BD1C10("\\"AccountStorage\\"", 4, "<>", 0, {x});'''
for na in(0,1):
  m=(NOAL if na else "    ")+f"Optional_140C516A0 sub_0000000140C462C0(const Request_{v}* pRequest, Guard_140C44300* pGuard);   // 0x0000000140C462C0\n"
  h='#include <atomic>\n'+IMPORTS+GU+f'''inline void* operator new(unsigned long long, void* p) {{ return p; }}
struct Object_140C0FAB0
{{
    char unk0x000[0xDA8];

    Object_140C0FAB0(Object_140C0FAB0&& tOther);   // 0x0000000140C0FAB0
}};
struct Record_140C0B2C0
{{
    ~Record_140C0B2C0();   // 0x0000000140C0B2C0
}};
// A record that may be missing.
struct Optional_140C516A0
{{
    alignas(8) char tValue[0xDA8];          // 0x000
    bool bHasValue;                         // 0xDA8

    Optional_140C516A0() : bHasValue(false) {{}}
    Optional_140C516A0(Optional_140C516A0&& tOther) : bHasValue(tOther.bHasValue)
    {{
        if (bHasValue)
            new (tValue) Object_140C0FAB0(static_cast<Object_140C0FAB0&&>(*(Object_140C0FAB0*)tOther.tValue));
    }}
    ~Optional_140C516A0()
    {{
        if (bHasValue)
            ((Record_140C0B2C0*)tValue)->~Record_140C0B2C0();
        bHasValue = false;
    }}
}};
struct Request_{v};
'''+INFOS(v,f"Request_{v}")+f'''struct Store_{v}
{{
    int sub_0000000140C490F0(const Text_{v}* pName, Infos_{v}* pInfos);   // 0x0000000140C490F0
    // iblis: differs this caller tests the result, which the other caller leaves alone
{m}}};
'''+stor(v,0)
  h=h.replace("    bool IsReady() const",f"    Optional_140C516A0 sub_0000000140C0E230(const Text_{v}* pBattleTag);\n\n    bool IsReady() const")
  for o,call in enumerate((f"Optional_140C516A0 tRecord = pSession->tStore.sub_0000000140C462C0(tInfos.pData, &tGuard);\n            if (tRecord.bHasValue)\n                return tRecord;",f"Optional_140C516A0 tRecord(pSession->tStore.sub_0000000140C462C0(tInfos.pData, &tGuard));\n            if (tRecord.bHasValue)\n                return static_cast<Optional_140C516A0&&>(tRecord);")):
   for e,early in enumerate((0,1)):
    s=h+f'''
// Gets the record of the account that a full BattleTag stands for, when there is one.
// 0x0000000140C0E230
Optional_140C516A0 AccountStorage_{v}::sub_0000000140C0E230(const Text_{v}* pBattleTag)
{{
    if (IsReady())
    {{
        Infos_{v} tInfos;
        const int nResult = pSession->tStore.sub_0000000140C490F0(pBattleTag, &tInfos);
        if (tInfos.nCount == 1)
        {{
            Guard_140C44300 tGuard(0);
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
    return Optional_140C516A0();
}}
'''
    w(v,f'a{na}{o}{e}',s)
