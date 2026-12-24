// PARTY_ForAllMembersDo: calls the callback for every member of the party that is in the game.
// After Iblis-Codex's PARTY_ForAllMembersDo (Source/D2Game/UNIT/Party.cpp).
#include "D2Assert.h"


struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char unk0x010[0x148];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2PartyNodeStrc
{
    int nUnitGUID;                          // 0x00
    char unk0x04[0x4];
    D2PartyNodeStrc* pNext;                 // 0x08
};
struct D2PartyStrc
{
    unsigned short nPartyId;                // 0x00
    char unk0x02[0x6];
    D2PartyNodeStrc* pPartyNodes;           // 0x08
    D2PartyStrc* pNext;                     // 0x10
};
struct D2PartyControlStrc
{
    char unk0x00[0x8];
    D2PartyStrc* pFirst;                    // 0x08
};
struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char unk0x3630[0x2030];
    D2PartyControlStrc* pPartyControl;      // 0x5660
};
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);



// Its body in view (non-original): the link knew that it leaves r8 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2UnitStrc** ppBucket = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

__forceinline D2PartyStrc* PARTY_FindParty(D2GameStrc* pGame, unsigned short nPartyId)
{
    D2PartyControlStrc* pPartyControl = pGame->pPartyControl;
    D2_ASSERT(pPartyControl);
    for (D2PartyStrc* pParty = pPartyControl->pFirst; pParty; pParty = pParty->pNext)
    {
        if (pParty->nPartyId == nPartyId)
            return pParty;
    }
    return nullptr;
}

// 0x0000000140332B40
void PARTY_ForAllMembersDo(D2GameStrc* pGame, unsigned short nPartyId, PLAYERCALLBACK pfnCallback, void* pArg)
{
    D2PartyStrc* pParty = PARTY_FindParty(pGame, nPartyId);
    if (!pParty || nPartyId == 0xFFFF)
        return;
    for (D2PartyNodeStrc* pNode = pParty->pPartyNodes; pNode; pNode = pNode->pNext)
    {
        D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pGame, 0, pNode->nUnitGUID);
        if (pPlayer)
            pfnCallback(pGame, pPlayer, pArg);
    }
}
