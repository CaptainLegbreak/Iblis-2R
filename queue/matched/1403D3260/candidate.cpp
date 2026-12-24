#include "D2Assert.h"
// Quest 6 timer step: on the 10th tick runs the first callback over every player with the quest's monster (looked
// up by its GUID); on the 12th, unless the quest state is already 3 or 13, clears the status flags, sets state 3 and
// runs the second callback over every player.
struct D2ActiveRoomStrc;
struct D2UnitStrc{int dwUnitType,cls;unsigned dwUnitId;char padC[0x14c];D2UnitStrc* pListNext;};
struct D2GameStrc{char pad[0x2230];D2UnitStrc* pPlayerList[128];D2UnitStrc* pMonsterList[128];D2UnitStrc* pObjectList[128];D2UnitStrc* pItemList[128];D2UnitStrc* pMissileList[128];};
// The unit list slot for a GUID, kept out of line; internal linkage lets the compiler keep values in volatile
// registers across the call, as LTCG did.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int,D2GameStrc*,unsigned);
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

// Real SUNIT_GetServerUnit object lookup, inlined by LTCG.
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppSlot = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (!ppSlot)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppSlot; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
    return nullptr;
}

struct D2Act2Quest1Strc
{
    char p0[0x18C];
    unsigned int nMonsterGUID;          // 0x18C
    char p190[0x02];
    unsigned short nTicks;              // 0x192 (0x1B2 in the quest data)
};
struct D2QuestDataStrc{char p0[8];D2GameStrc*pGame;unsigned char p10,bNotIntro,p12,nState;char p14[8];unsigned char nStatusFlags;char p1D[3];D2Act2Quest1Strc tQuestDataEx;};
using QUESTUNITITERATE=int(*)(D2GameStrc*,D2UnitStrc*,void*);
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x000000014032D5F0
// iblis: differs source-backed generic gameplay callback signature and typed game prefix have the same pointer ABI as legacy void-callback declarations.
int sub_00000001403D3160(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x00000001403D3160
int sub_00000001403D21B0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403D21B0
inline void QUESTS_UnitIterate(D2QuestDataStrc*q,int state,D2UnitStrc*u,QUESTUNITITERATE cb,bool iterate){q->nState=(unsigned char)state;if(iterate){D2_ASSERT(cb);SUNIT_IterateUnitsOfType(q->pGame,0,u,cb);}}

// 0x00000001403D3260
bool sub_00000001403D3260(D2GameStrc* pGame, D2QuestDataStrc* pQuest)
{
    D2Act2Quest1Strc* pEx = &pQuest->tQuestDataEx;
    ++pEx->nTicks;
    if (pEx->nTicks == 10)
    {
        D2UnitStrc* pMonster = SUNIT_GetServerUnit(pGame, 1, pEx->nMonsterGUID);
        SUNIT_IterateUnitsOfType(pGame, 0, pMonster, sub_00000001403D3160);
        return false;
    }
    if (pEx->nTicks == 12)
    {
        if (pQuest->nState != 3 && pQuest->nState != 13)
        {
            pQuest->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuest, 3, nullptr, reinterpret_cast<QUESTUNITITERATE>(sub_00000001403D21B0), true);
        }
        return true;
    }
    return false;
}
