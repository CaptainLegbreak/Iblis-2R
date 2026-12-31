#include "D2Assert.h"
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char pad00C[0x1BD - 0x0C];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct PetType_1400F5CB0
{
    int n00;                                // 0x00
    unsigned int nFlags;                    // 0x04
    int nGroup;                             // 0x08
    char pad0C[0xC8 - 0x0C];
};
struct D2DataTablesStrc
{
    char pad0000[0x12D8];
    PetType_1400F5CB0* pPetTypeTxt;        // 0x12D8
    unsigned long long nPetTypes12E0;       // 0x12E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;                              // 0x04
    int dwUnitId;                           // 0x08
    int dwOwnerId;                          // 0x0C
};
sub_0000000140C6D100_Link* sub_00000001400F5790(unsigned int dwUnitId);   // 0x00000001400F5790
struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;                                // 0x048
    char pad4C[0x5A - 0x4C];
    unsigned short wPartyId;                // 0x05A
    char pad5C[0x78 - 0x5C];
    Node_00000001400E7DA0* pNodes;          // 0x078
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;           // 0x148
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628

inline unsigned char UNITS_GetVersion(Unit* pUnit) { return !pUnit ? 0 : pUnit->nItemsTxtVersion; }
__forceinline PetType_1400F5CB0* GetPetType_1400F5CB0(unsigned char nVersion, int nType)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nType < 0)
        return nullptr;
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if (static_cast<unsigned long long>(nType) >= pTables->nPetTypes12E0)
        return nullptr;
    return &pTables->pPetTypeTxt[nType];
}
static bool HasNode(Unit_00000001400E7DA0* pUnit, int nId)
{
    if (pUnit->nId == nId)
        return true;
    for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return true;
    }
    return false;
}
__forceinline Unit_00000001400E7DA0* FindUnit(int nId)
{
    Unit_00000001400E7DA0* pUnit = g_0000000141DE5628;
    if (nId == -1)
        return nullptr;
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (HasNode(pUnit, nId))
            return pUnit;
    }
    return nullptr;
}
__forceinline Unit_00000001400E7DA0* FindUnit2(int nId)
{
    Unit_00000001400E7DA0* pUnit = nullptr;
    if (nId != -1)
    {
        for (pUnit = g_0000000141DE5628; pUnit; pUnit = pUnit->pNext)
        {
            if (HasNode(pUnit, nId))
                break;
        }
    }
    return pUnit;
}
// How many players share a player's party, 0 when the player isn't on the roster.
__forceinline int CountParty(const Unit_00000001400E7DA0* pUnit)
{
    int nCount = 0;
    Unit_00000001400E7DA0* p = g_0000000141DE5628;
    if (!pUnit)
        return 0;
    for (; p; p = p->pNext)
        if (p->wPartyId == pUnit->wPartyId)
            ++nCount;
    return nCount;
}
__forceinline bool SameParty(int nFirstId, int nSecondId)
{
    Unit_00000001400E7DA0* const pFirst = FindUnit(nFirstId);
    if (CountParty(pFirst) <= 1 || pFirst->wPartyId == 0xFFFF)
        return false;
    Unit_00000001400E7DA0* const pSecond = FindUnit(nSecondId);
    if (CountParty(pSecond) <= 1)
        return false;
    return pFirst->wPartyId == pSecond->wPartyId;
} 

// How a pet stands to the player: 0 when it isn't known, 1 when it is the player's own, 2 when it belongs to somebody in
// the player's party and 3 when pets of its type belong to nobody.
// 0x00000001400F58F0
int sub_00000001400F58F0(unsigned int nUnitId)
{
    const sub_0000000140C6D100_Link* const pPet = sub_00000001400F5790(nUnitId);
    if (pPet)
    {
        const int nType = pPet->nType;
        const PetType_1400F5CB0* const pType = GetPetType_1400F5CB0(UNITS_GetVersion(sub_000000014006B290(g_PlayerIndex)), nType);
        if (!pType || !(pType->nFlags & 0x10))
            return 3;
        const Unit* const pPlayer = sub_000000014006B290(g_PlayerIndex);
        int nPlayerId = -1;
        if (pPlayer)
            nPlayerId = pPlayer->id;
        if (pPet->dwOwnerId == nPlayerId)
            return 1;
        if (SameParty(nPlayerId, pPet->dwOwnerId))
            return 2;
    }
    return 0;
}
