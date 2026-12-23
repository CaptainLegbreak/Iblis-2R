#include "D2Assert.h"

struct D2UnitStrc;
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
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomDataStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomDataStrc* data;                   // 0x18
};
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x78];
    StatList* stats;                        // 0x88
    char unk0x90[0x48];
    void* pUnkD8;                           // 0xD8
    char unk0xE0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SearchStrc;
struct Unit;
void sub_000000014037E3D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void (*pfCallback)(void*, D2UnitStrc*, D2SearchStrc*), D2SearchStrc* pSearch);   // 0x000000014037E3D0
struct Unit_1403102D0;
void sub_00000001403102D0(void* pGame, Unit_1403102D0* pUnit, int* pCount);   // 0x00000001403102D0
unsigned short PartyId(void* pUnkD8, D2UnitStrc* pUnit);   // 0x000000014037E960
int sub_0000000140283BB0(Unit* unit);   // 0x0000000140283BB0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
int sub_0000000140254590(Unit* unit, int stat, unsigned short layer);   // 0x0000000140254590
void sub_00000001402544F0(D2UnitStrc*, int, int);   // 0x00000001402544F0
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

inline Unit* AsUnit(D2UnitStrc* pUnit) { return reinterpret_cast<Unit*>(pUnit); }

inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
inline unsigned short SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return PartyId(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}
inline D2PartyStrc* PARTY_FindParty(D2GameStrc* pGame, unsigned short nPartyId)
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
inline void PARTY_CountLivingUnits(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pCount)
{
    sub_000000014037E3D0(pGame, pUnit, reinterpret_cast<void (*)(void*, D2UnitStrc*, D2SearchStrc*)>(sub_00000001403102D0), reinterpret_cast<D2SearchStrc*>(pCount));
}
inline int PARTY_GetLivingUnitsInSameLevel(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    int nCount = 0;
    PARTY_CountLivingUnits(pGame, pUnit, &nCount);
    return nCount;
}
inline void PARTY_CalculatePickAndDrop(int* pGoldToPick, int* pGoldToDrop, D2UnitStrc* pUnit, int nGoldValue)
{
    const int nGoldLimit = sub_0000000140283BB0(AsUnit(pUnit));
    const int nGold = STATLIST_UnitGetStatValue(pUnit, 14, 0);
    *pGoldToPick = nGoldValue;
    *pGoldToDrop = 0;
    if (nGold + nGoldValue > nGoldLimit)
    {
        *pGoldToPick = nGoldLimit - nGold;
        *pGoldToDrop = nGoldValue - *pGoldToPick;
    }
}
inline void PLRTRADE_AddGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
        return;
    const int nNewValue = sub_0000000140254590(AsUnit(pUnit), nStat, 0) + nValue;
    if (nNewValue < 0 || (pUnit->dwUnitType == 0 && nNewValue > sub_0000000140283BB0(AsUnit(pUnit))))
        sub_0000000140254410(AsUnit(pUnit), nStat, 0, 0);
    else
        sub_00000001402544F0(pUnit, nStat, nValue);
}

// Shares gold that a player picks up with the party members on its level; returns what nobody can carry.
// 0x000000014037E620
int PARTY_ShareGoldDrop(D2GameStrc* pGame, D2UnitStrc* pUnit, int nGoldValue)
{
    int nGoldToPick;
    int nGoldToDrop;
    const int nLivingUnits = PARTY_GetLivingUnitsInSameLevel(pGame, pUnit);
    if (nLivingUnits <= 1)
    {
        PARTY_CalculatePickAndDrop(&nGoldToPick, &nGoldToDrop, pUnit, nGoldValue);
        PLRTRADE_AddGold(pUnit, 14, nGoldToPick);
        return nGoldToDrop;
    }

    D2PartyStrc* pParty = PARTY_FindParty(pGame, SUNIT_GetPartyId(pUnit));
    if (!pParty)
    {
        PARTY_CalculatePickAndDrop(&nGoldToPick, &nGoldToDrop, pUnit, nGoldValue);
        PLRTRADE_AddGold(pUnit, 14, nGoldToPick);
        return nGoldToDrop;
    }

    const int nDividedGold = nGoldValue / nLivingUnits;
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit));
    for (D2PartyNodeStrc* pPartyNode = pParty->pPartyNodes; pPartyNode; pPartyNode = pPartyNode->pNext)
    {
        D2UnitStrc* pPartyMember = SUNIT_GetServerUnit(pGame, 0, pPartyNode->nUnitGUID);
        if (pPartyMember && pPartyMember != pUnit)
        {
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPartyMember);
            if (pRoom && DUNGEON_GetLevelIdFromRoom(pRoom) == nLevelId && pUnit && pUnit->mode != 0 && pUnit->mode != 17)
            {
                PARTY_CalculatePickAndDrop(&nGoldToPick, &nGoldToDrop, pPartyMember, nDividedGold);
                PLRTRADE_AddGold(pPartyMember, 14, nGoldToPick);
                nGoldValue += nGoldToDrop - nDividedGold;
            }
        }
    }

    PARTY_CalculatePickAndDrop(&nGoldToPick, &nGoldToDrop, pUnit, nGoldValue);
    PLRTRADE_AddGold(pUnit, 14, nGoldToPick);
    return nGoldToDrop;
}
