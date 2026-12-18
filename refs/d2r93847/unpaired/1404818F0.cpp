// 0x00000001404818F0  Source/D2Game/Game/SCmd.cpp
// Adapted from Iblis-Codex SCMD_ShouldSendPartyLifeUpdate and SCMD_ShouldSendLifeUpdate (1.14d,
// Source/D2Game/GAME/SCmd.cpp) and D2MOO (MIT): whether a player should be told a unit's life again. For a party
// member the last life sent is kept per unit in the player's list; D2R adds the player's own minions, whose record
// lives in the monster data.
#include "D2Assert.h"

struct D2GameStrc;

inline void* operator new(size_t, void* pMemory) noexcept
{
    return pMemory;
}

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2AllocatorStrc;

struct D2AllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(D2AllocatorStrc* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(D2AllocatorStrc* pAllocator, void* pBlock);   // +0x20
};

struct D2AllocatorStrc
{
    const D2AllocatorVTable* pVTable;
};

struct D2LifeSyncStrc
{
    int nUnitGUID;                                   // +0x00
    int nLifePercentage;                             // +0x04
    int nLevelId;                                    // +0x08
    unsigned char nUpdateCount;                      // +0x0C
    D2LifeSyncStrc* pNext;                           // +0x10
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xE8];
    D2LifeSyncStrc* pPartyLifeList;                  // +0xE8
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x48];
    D2LifeSyncStrc tLifeSync;                        // +0x48
};

struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
unsigned short PARTY_GetPartyIdForUnitOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140506D40
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80

inline D2MonsterDataStrc* UnitGetMonsterInfo(D2UnitStrc* hUnit)
{
    if (!(hUnit && UNITS_GetUnitType(hUnit) == 1))
    {
        if ([](...) -> bool
        {
#line 332 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: hUnit && UnitGetType(hUnit) == UNIT_MONSTER" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (!hUnit || UNITS_GetUnitType(hUnit) != 1)
    {
        return nullptr;
    }

    if (!hUnit->pMonsterData)
    {
        if ([](...) -> bool
        {
#line 339 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptUnit->uTypeData.ptMonsterInfo" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    return hUnit->pMonsterData;
}

static inline int SCMD_ShouldSendLifeUpdate(int nLifePercentage, D2LifeSyncStrc* pLifeSync)
{
    int nDiff = nLifePercentage - pLifeSync->nLifePercentage;
    if (nDiff)
    {
        if (nDiff < 0)
        {
            nDiff = -nDiff;
        }

        if (nDiff > 8)
        {
            pLifeSync->nUpdateCount = 0;
            pLifeSync->nLifePercentage = nLifePercentage;
            return 1;
        }

        if (++pLifeSync->nUpdateCount > 6)
        {
            pLifeSync->nUpdateCount = 0;
            pLifeSync->nLifePercentage = nLifePercentage;
            return 1;
        }
    }

    return 0;
}

static inline int SCMD_ShouldSendPartyMemberLifeUpdate(D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nLifePercentage, int nLevelId)
{
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pPlayer);
    if (!pGame)
    {
        return 0;
    }

    const unsigned short nPartyId = PARTY_GetPartyIdForUnitOwner(pGame, pPlayer);
    if (nPartyId == 0xFFFF || nPartyId != PARTY_GetPartyIdForUnitOwner(pGame, pUnit))
    {
        return 0;
    }

    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (!pPlayerData)
    {
        return 0;
    }

    D2LifeSyncStrc* pLifeSync = pPlayerData->pPartyLifeList;
    const int nUnitGUID = UNITS_GetUnitId(pUnit, "D2Game\\src\\Game\\SCmd.cpp", 1893);
    int bFound = 0;
    while (!bFound)
    {
        if (!pLifeSync)
        {
            sub_0000000140A20BB0();
            D2AllocatorStrc* pAllocator = sub_0000000140A20C80();
            void* (*pfAlloc)(D2AllocatorStrc*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
        pLifeSync = new (pfAlloc(pAllocator, sizeof(D2LifeSyncStrc), 16)) D2LifeSyncStrc();
            pLifeSync->pNext = pPlayerData->pPartyLifeList;
            pPlayerData->pPartyLifeList = pLifeSync;
            pLifeSync->nUnitGUID = nUnitGUID;
            bFound = 1;
        }
        else if (nUnitGUID == pLifeSync->nUnitGUID)
        {
            bFound = 1;
        }
        else
        {
            pLifeSync = pLifeSync->pNext;
        }
    }

    if (pLifeSync->nLevelId != nLevelId)
    {
        pLifeSync->nLifePercentage = nLifePercentage;
        pLifeSync->nLevelId = nLevelId;
        return 1;
    }

    return SCMD_ShouldSendLifeUpdate(nLifePercentage, pLifeSync);
}

// 0x00000001404818F0
int SCMD_ShouldSendPartyLifeUpdate(D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nLifePercentage, int nLevelId)
{
#line 1927 "D2Game\\src\\Game\\SCmd.cpp"
    D2_ASSERT(pPlayer);
#line 1928 "D2Game\\src\\Game\\SCmd.cpp"
    D2_ASSERT(pUnit);
    const int nUnitType = UNITS_GetUnitType(pUnit);
    if (nUnitType != 0)
    {
        if (nUnitType == 1 && AIGENERAL_GetAiOwner(pUnit) == pPlayer)
        {
            D2MonsterDataStrc* pMonsterData = UnitGetMonsterInfo(pUnit);
            if (pMonsterData)
            {
                D2LifeSyncStrc* pLifeSync = &pMonsterData->tLifeSync;
                if (pLifeSync && pLifeSync->nLifePercentage != nLifePercentage)
                {
                    return SCMD_ShouldSendLifeUpdate(nLifePercentage, pLifeSync);
                }
            }
        }

        return 0;
    }

    return SCMD_ShouldSendPartyMemberLifeUpdate(pPlayer, pUnit, nLifePercentage, nLevelId);
}
