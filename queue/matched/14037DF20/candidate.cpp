// PARTY_LeaveParty: takes a player out of its party, tells everyone, and removes the party when one member or none is left.
// After Iblis-Codex's PARTY_LeaveParty (Source/D2Game/UNIT/Party.cpp).
#include "D2Assert.h"

struct HeapInit_1407D0100;
struct IAllocator_415AEB00;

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
struct Allocator_14037DF20
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);

extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

void sub_000000014035ECA0(D2UnitStrc* pPlayer, D2UnitStrc* pUnit);   // 0x000000014035ECA0
void sub_0000000140378EF0(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x0000000140378EF0
unsigned short sub_000000014037E960(void* context, D2UnitStrc* player);   // 0x000000014037E960
void sub_00000001404167D0(void* unused, D2UnitStrc* a, D2UnitStrc* b);   // 0x00000001404167D0
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

inline void FOG_Free(void* pMemory)
{
    sub_00000001407D0100();
    reinterpret_cast<Allocator_14037DF20*>((char*)&allocator)->Free(pMemory);
}

// Its body in view (non-original): the link knew that it leaves r8 alone.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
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
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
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

inline void PARTYSCREEN_RefreshPartyRelationsAfterLeave(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378EF0(pGame, reinterpret_cast<PLAYERCALLBACK>(sub_00000001404167D0), pUnit);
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

inline int PARTY_GetPartyMemberCount(D2GameStrc* pGame, unsigned short nPartyId)
{
    D2PartyStrc* pParty = PARTY_FindParty(pGame, nPartyId);
    int nCount = 0;
    if (!pParty)
    {
        return -1;
    }

    for (D2PartyNodeStrc* pPartyNode = pParty->pPartyNodes; pPartyNode; pPartyNode = pPartyNode->pNext)
    {
        ++nCount;
    }

    return nCount;
}

inline void PARTY_FreeParty(D2PartyStrc* pParty, D2GameStrc* pGame)
{
    D2PartyNodeStrc* pNode = pParty->pPartyNodes;
    while (pNode)
    {
        D2UnitStrc* pMember = SUNIT_GetServerUnit(pGame, 0, pNode->nUnitGUID);
        D2_ASSERT(pMember);
        PARTYSCREEN_RefreshPartyRelationsAfterLeave(pGame, pMember);
        sub_000000014035ECA0(pMember, pMember);
        D2PartyNodeStrc* pNext = pNode->pNext;
        FOG_Free(pNode);
        pNode = pNext;
    }
    FOG_Free(pParty);
}

inline void PARTY_RemoveParty(D2GameStrc* pGame, unsigned short nPartyId)
{
    D2PartyControlStrc* pPartyControl = pGame->pPartyControl;
    D2PartyStrc* pPrevious = nullptr;
    D2_ASSERT(pPartyControl);
    for (D2PartyStrc* pParty = pPartyControl->pFirst; pParty; pParty = pParty->pNext)
    {
        if (pParty->nPartyId == nPartyId)
        {
            if (pPrevious)
                pPrevious->pNext = pParty->pNext;
            else
                pPartyControl->pFirst = pParty->pNext;
            PARTY_FreeParty(pParty, pGame);
            return;
        }
        pPrevious = pParty;
    }
}

// 0x000000014037DF20
void PARTY_LeaveParty(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2PartyNodeStrc* pPreviousPartyNode = nullptr;
    int nUnitGUID = -1;
    const int nType = pUnit ? (nUnitGUID = pUnit->id, pUnit->dwUnitType) : 6;
    D2_ASSERT(nType == 0);
    const unsigned short nPartyId = sub_000000014037E960(pGame, pUnit);
    if (nPartyId == 0xFFFF)
        return;

    D2PartyStrc* ptParty = PARTY_FindParty(pGame, nPartyId);
    D2_ASSERT(ptParty);
    for (D2PartyNodeStrc* pPartyNode = ptParty->pPartyNodes; pPartyNode; pPartyNode = pPartyNode->pNext)
    {
        if (pPartyNode->nUnitGUID == nUnitGUID)
        {
            if (pPreviousPartyNode)
                pPreviousPartyNode->pNext = pPartyNode->pNext;
            else
                ptParty->pPartyNodes = pPartyNode->pNext;
            PARTYSCREEN_RefreshPartyRelationsAfterLeave(pGame, pUnit);
            sub_000000014035ECA0(pUnit, pUnit);
            FOG_Free(pPartyNode);
            break;
        }
        pPreviousPartyNode = pPartyNode;
    }

    if (PARTY_GetPartyMemberCount(pGame, nPartyId) <= 1)
        PARTY_RemoveParty(pGame, nPartyId);
}
