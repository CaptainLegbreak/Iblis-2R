// 0x000000014045CE90  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit06_SpawnMonster (1.14d 0x005AA1C0). D2R narrows the monstats count
// (Fog NarrowCast.h) and passes a flags word after the mode.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2MissilesTxt
{
    char _unk0x00[0x70];
    int n70;                                         // +0x70
    int n74;                                         // +0x74
};

struct D2DataTables
{
    char _unk0x000[0xF60];
    unsigned long long nMonStatsTxtRecordCount;      // +0xF60
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* D2GAME_SpawnPresetMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nClassId, int nX, int nY, int nMode, short nFlags);   // 0x000000014050A050

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x000000014045CE90
int sub_000000014045CE90(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 3544 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    if (pMissilesTxtRecord->n70 < 0 || pMissilesTxtRecord->n70 >= NarrowCount<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMonStatsTxtRecordCount))
    {
        return 1;
    }

    int nSpawnMode = 1;
    if (pMissilesTxtRecord->n74 >= 0 && pMissilesTxtRecord->n74 < 16)
    {
        nSpawnMode = pMissilesTxtRecord->n74;
    }

    const int nY = UNITS_GetClientY(pMissile);
    const int nX = UNITS_GetClientX(pMissile);
    const int nMonsterId = pMissilesTxtRecord->n70;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
    D2GAME_SpawnPresetMonster(pGame, pRoom, nMonsterId, nX, nY, nSpawnMode, 0);
    return 1;
}
