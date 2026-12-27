// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"
#include <cstdlib>
#include <cstring>

struct D2UnitStrc;
struct D2GameStrc;

struct D2LifeSyncStrc
{
    int nUnitGUID;                          // 0x00
    int nLifePercentage;                    // 0x04
    int nLevelId;                           // 0x08
    unsigned char nUpdateCount;             // 0x0C
    D2LifeSyncStrc* pNext;                  // 0x10
};
struct D2PlayerDataStrc
{
    char unk0x00[0xE8];
    D2LifeSyncStrc* pPartyLifeList;         // 0xE8
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x18[0xC0];
    D2GameStrc* pUnkD8;                     // 0x0D8
};

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void (*pReserved)();                    // 0x00
    void* (*Alloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;                   // 0x00
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
void sub_000000014075F1C0();   // 0x000000014075F1C0
// iblis: differs the same objects under the type names this unit uses
unsigned short sub_00000001403330E0(void* pGame, D2UnitStrc* pUnit);   // 0x00000001403330E0

inline IAllocator_415AEB00* FOG_GetAllocator()
{
    sub_000000014075F1C0();
    return &allocator;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline D2LifeSyncStrc* SCMD_AddPartyLifeSync(D2PlayerDataStrc* pPlayerData, int nUnitGUID)
{
    D2LifeSyncStrc* pSync = static_cast<D2LifeSyncStrc*>(FOG_GetAllocator()->pVtbl->Alloc(&allocator, sizeof(D2LifeSyncStrc), 16));
    memset(pSync, 0, sizeof(*pSync));
    pSync->pNext = pPlayerData->pPartyLifeList;
    pPlayerData->pPartyLifeList = pSync;
    pSync->nUnitGUID = nUnitGUID;
    return pSync;
}

inline bool SCMD_IsLifeSyncEnd(D2LifeSyncStrc* pSync, int nUnitGUID)
{
    return !pSync || nUnitGUID == pSync->nUnitGUID;
}

inline D2LifeSyncStrc* SCMD_GetPartyLifeSync(D2PlayerDataStrc* pPlayerData, D2UnitStrc* pUnit)
{
    D2LifeSyncStrc* pSync = pPlayerData->pPartyLifeList;
    const int nUnitGUID = UNITS_GetUnitId(pUnit);
    while (!SCMD_IsLifeSyncEnd(pSync, nUnitGUID))
        pSync = pSync->pNext;
    if (!pSync)
        pSync = SCMD_AddPartyLifeSync(pPlayerData, nUnitGUID);
    return pSync;
}

inline int SCMD_ShouldSendLifeUpdate(D2LifeSyncStrc* pSync, int nLifePercentage, int nLevelId)
{
    if (pSync->nLevelId != nLevelId)
    {
        pSync->nLifePercentage = nLifePercentage;
        pSync->nLevelId = nLevelId;
        return 1;
    }
    int nDifference = nLifePercentage;
    nDifference -= pSync->nLifePercentage;
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: an empty loop, no code; settles the order of the instructions
    if (!nDifference)
        return 0;
    if ((nDifference < 0 ? pSync->nLifePercentage - nLifePercentage : nDifference) > 8)
    {
        pSync->nUpdateCount = 0;
        pSync->nLifePercentage = nLifePercentage;
        return 1;
    }
    if (++pSync->nUpdateCount > 6)
    {
        pSync->nUpdateCount = 0;
        pSync->nLifePercentage = nLifePercentage;
        return 1;
    }
    return 0;
}

// Whether a player should be told the life of a member of the party again.
// 0x00000001403117E0
int SCMD_ShouldSendPartyLifeUpdate(D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nLifePercentage, int nLevelId)
{
    D2_ASSERT(pPlayer);
    D2GameStrc* pGame = pPlayer->pUnkD8;
    if (!pGame)
        return 0;
    const unsigned short nPartyId = sub_00000001403330E0(pGame, pPlayer);
    if (nPartyId == 0xFFFF || nPartyId != sub_00000001403330E0(pGame, pUnit))
        return 0;
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (!pPlayerData)
        return 0;
    D2LifeSyncStrc* pSync = SCMD_GetPartyLifeSync(pPlayerData, pUnit);
    return SCMD_ShouldSendLifeUpdate(pSync, nLifePercentage, nLevelId);
}
