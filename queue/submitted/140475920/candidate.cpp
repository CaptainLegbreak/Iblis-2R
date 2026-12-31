#include "D2Assert.h"
#include <new>

struct D2UnitStrc;

struct D2GameStrc;
struct D2MonsterDataStrc;
struct StatList
{
    char p000[0x1C];
    int flags;                              // 0x01C
    char p020[0x48];
    StatList* previous;                    // 0x068
    char p070[0x20];
    StatList* last;                  // 0x090
    StatList* lastDynamic;                     // 0x098
    char p0A0[0xA50];
    unsigned int aBits[32];                 // 0xAF0
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2DynamicPathStrc
{
    unsigned short nFracX;                  // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nFracY;                  // 0x04
    unsigned short nY;                      // 0x06
};

struct D2StaticCoordsStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticCoordsStrc* pStaticPath;
    };
    char p040[0x48];
    StatList* stats;                        // 0x088
    char p090[0x30];
    char p0C0[0x58];
    unsigned int dwDropItemCode;                // 0x118
    char p11C[0x8];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char p130[0x18];
    char p148[0x75];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DataTablesStrc
{
    char p000[0x298];
    int nFlagCount;                         // 0x298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// The bit masks as the link knew them, so that their values end up in the code.
static const int g_aMasks[32] = {
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000,
    0x10000000, 0x20000000, 0x40000000, static_cast<int>(0x80000000),
};

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int DATATBLS_GetNumStates(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nFlagCount;
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlagEx |= dwFlag;
    else
        pUnit->dwFlagEx &= ~dwFlag;
}

struct Record_140180910
{
    char p00[0x10];
    unsigned char nFlags[4];                // 0x10
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

inline void UNITS_SetSecondaryFlag(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->secondaryFlags |= dwFlag;
    else
        pUnit->secondaryFlags &= ~dwFlag;
}

__forceinline void STATLIST_ToggleState(D2UnitStrc* pUnit, int nState, int bSet)
{
    if (!pUnit)
        return;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return;
    if (!(pStats->flags & 0x80000000))
        return;
    if (nState < 0 || nState >= 0x1FF)
        return;
    const unsigned int nOld = pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
    if (bSet)
        pStats->aBits[nState >> 5] |= g_aMasks[nState & 31];
    else
        pStats->aBits[nState >> 5] &= ~g_aMasks[nState & 31];
    const unsigned int nNew = pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
    if (nOld == nNew)
        return;
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    unsigned int* pChanged = &pStats->aBits[(DATATBLS_GetNumStates(nVersion) + 31) / 32];
    pChanged[nState >> 5] |= g_aMasks[nState & 31];
    Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
    if (!pRecord)
        return;
    if (bSet && (pRecord->nFlags[2] & g_aMasks[1]))
        UNITS_SetSecondaryFlag(pUnit, 8, 1);
}

__forceinline void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet)
{
    if (nState < 0 || nState >= DATATBLS_GetNumStates(UNITS_GetVersion(pUnit)))
        return;
    STATLIST_ToggleState(pUnit, nState, bSet);
    sub_0000000140262540(pUnit);
}
struct D2ActiveRoomStrc;
inline unsigned long long SEED_Roll64(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return lSeed;
}
struct SpawnArgs_1403E4640
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned int n20;                       // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    void* p38;                              // 0x38
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
__declspec(noalias) D2ActiveRoomStrc* COLLISION_GetFreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pField, int nSize, unsigned int nMask, unsigned int nFieldMask, int nArg7, int nMaxDistance, int nArg9);   // 0x0000000140265040
// iblis: differs the same room and coordinates under this unit's type names
struct D2UnkMonCreateStrc;
D2UnitStrc* Spawn(D2UnkMonCreateStrc* pArgs);   // 0x00000001403E3D80
inline D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_1403E4640 t;
    t.p38 = nullptr;
    t.n20 = 0;
    t.n2C = n2C;
    t.n18 = nMonsterId;
    t.n1C = nMode;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.p10 = nullptr;
    t.n30 = nFlags;
    t.nX = nX;
    t.nY = nY;
    return Spawn((D2UnkMonCreateStrc*)&t);
}

// Lets one of two kinds of monster appear at a free spot beside the unit, and marks it.
// 0x0000000140475920
void sub_0000000140475920(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2CoordStrc tCoord;
    tCoord.nX = UNITS_GetX(pUnit);
    tCoord.nY = UNITS_GetY(pUnit);
    const short aClasses[3] = { 0x2DC, 0x2DB, 0x2DD };
    const int aModes[3] = { 1, 7, 8 };
    const unsigned long long nKind = SEED_Roll64(&pUnit->tSeed) & 1;
    D2ActiveRoomStrc* pOwnRoom = UNITS_GetRoom(pUnit);
    D2ActiveRoomStrc* pRoom = COLLISION_GetFreeCoordinatesImpl(pOwnRoom, &tCoord, nullptr, 2, 0x100, 0x100, 0, 50, 1);
    if (!pRoom)
        return;
    D2UnitStrc* pMonster = D2GAME_SpawnMonster(pGame, pRoom, tCoord.nX, tCoord.nY, aClasses[nKind], aModes[nKind], -1, 0);
    if (!pMonster)
        return;
    UNITS_SetFlagEx(pMonster, 0x4000000, 1);
    STATES_ToggleState(pMonster, 0xB8, 1);
}
