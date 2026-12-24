// PARTY_AddPlayerToParty, after Iblis-Codex's PARTY_AddPlayerToParty (Source/D2Game/UNIT/Party.cpp).
#include "D2Assert.h"
#include <string.h>

struct HeapInit_14075F1C0;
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
struct Allocator_140332860
{
    virtual void Slot00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);   // 0x08
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};

extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Game_1403C2B40;
void sub_00000001403139F0(Game_1403C2B40* pGame, D2UnitStrc* pUnit);   // 0x00000001403139F0
int sub_00000001403F7450(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001403F7450
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

inline void* FOG_Alloc(unsigned long long nSize)
{
    sub_000000014075F1C0();
    return reinterpret_cast<Allocator_140332860*>((char*)&allocator)->Alloc(nSize, 0x10);
}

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

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

// Puts a player into a party (once), tells the player and pairs it with each member already in the party.
// 0x0000000140332670
int PARTY_AddPlayerToParty(D2GameStrc* pGame, unsigned short nPartyId, D2UnitStrc* pUnit)
{
    D2PartyStrc* pParty = PARTY_FindParty(pGame, nPartyId);
    const unsigned int nUnitGUID = UNITS_GetUnitId(pUnit);

    if (pParty)
    {
        D2_ASSERT(pUnit && pUnit->dwUnitType == 0);

        for (D2PartyNodeStrc* pNode = pParty->pPartyNodes; pNode; pNode = pNode->pNext)
        {
            if (pNode->nUnitGUID == (int)nUnitGUID)
                return 1;
        }
    }
    else
    {
        D2_ASSERT(false);
    }

    D2PartyNodeStrc* pPartyNode = (D2PartyNodeStrc*)FOG_Alloc(sizeof(D2PartyNodeStrc));
    memset(pPartyNode, 0, sizeof(D2PartyNodeStrc));
    D2_ASSERT(pPartyNode);
    pPartyNode->nUnitGUID = nUnitGUID;
    pPartyNode->pNext = pParty->pPartyNodes;
    pParty->pPartyNodes = pPartyNode;

    sub_00000001403139F0(reinterpret_cast<Game_1403C2B40*>(pGame), pUnit);

    for (D2PartyNodeStrc* pNode = pPartyNode->pNext; pNode; pNode = pNode->pNext)
    {
        D2UnitStrc* pMember = SUNIT_GetServerUnit(pGame, 0, pNode->nUnitGUID);
        if (pMember)
        {
            sub_00000001403F7450(reinterpret_cast<Game_1403C2B40*>(pGame), pUnit, pMember);
            sub_00000001403F7450(reinterpret_cast<Game_1403C2B40*>(pGame), pMember, pUnit);
        }
    }

    return 1;
}
