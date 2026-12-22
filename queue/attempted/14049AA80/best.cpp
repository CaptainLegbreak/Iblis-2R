#include <iso646.h>
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};

struct StatList;
struct StatRecord;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C - 0x04];
    int dwAnimMode;                         // 0x0C
    char unk0x10[0x38 - 0x10];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char unk0x40[0x88 - 0x40];
    StatList* pStatList;                    // 0x88
    char unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

struct SearchArgs_14049AA80
{
    D2UnitStrc* pTarget;                    // 0x00
    char unk0x08[0x18 - 0x08];
    int nDistance;                          // 0x18
    char unk0x1C[0x30 - 0x1C];
    int nLifePercent;                       // 0x30
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
struct Unit;
int sub_0000000140256210(Unit* pUnit);   // 0x0000000140256210
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline bool IsMonster(D2UnitStrc* pUnit) { return pUnit && pUnit->dwUnitType == UNIT_MONSTER; }
inline bool IsPlayer(D2UnitStrc* pUnit) { return pUnit && pUnit->dwUnitType == UNIT_PLAYER; }
inline bool IsUnit(D2UnitStrc* pUnit) { if (!pUnit) return false; if (pUnit->dwUnitType == UNIT_MONSTER) return true; return pUnit->dwUnitType == UNIT_PLAYER; }
inline bool Is1(D2UnitStrc* pUnit) { if (pUnit) { if (pUnit->dwUnitType == UNIT_MONSTER) return true; if (pUnit->dwUnitType == UNIT_PLAYER) return true; } return false; }
inline bool Is2(D2UnitStrc* pUnit) { return IsMonster(pUnit) or IsPlayer(pUnit); }
inline bool Is3(D2UnitStrc* pUnit) { return pUnit && (pUnit->dwUnitType == UNIT_MONSTER or pUnit->dwUnitType == UNIT_PLAYER); }
inline bool Is4(D2UnitStrc* pUnit) { if (!pUnit) return false; switch (pUnit->dwUnitType) { case UNIT_MONSTER: case UNIT_PLAYER: return true; } return false; }
inline bool Is5(D2UnitStrc* pUnit) { if (!IsMonster(pUnit)) { if (!IsPlayer(pUnit)) return false; } return true; }
inline bool IsAlive(D2UnitStrc* pUnit) { if (pUnit->dwUnitType == UNIT_MONSTER) { if (pUnit->dwAnimMode == 0) return false; if (pUnit->dwAnimMode == 12) return false; } return true; }
inline bool IsAlive2(D2UnitStrc* pUnit) { return !(IsMonster(pUnit) && (pUnit->dwAnimMode == 0 or pUnit->dwAnimMode == 12)); }
inline bool IsDeadM(D2UnitStrc* pUnit) { if (IsMonster(pUnit)) { return pUnit->dwAnimMode == 0 or pUnit->dwAnimMode == 12; } return false; }
inline bool IsDead(D2UnitStrc* pUnit) { return pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12; }

__forceinline int GetLife(D2UnitStrc* pUnit)
{
    StatList* pStatList = pUnit->pStatList;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, 6);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, 6 << 16, pRecord);
}

// Room search callback: remembers the nearest living player or monster, other than the searcher, whose life is at or
// below the given percentage of its maximum.
// 0x000000014049AA80
int sub_000000014049AA80(void* pGame, D2UnitStrc* pSearcher, D2UnitStrc* pUnit, SearchArgs_14049AA80* pArgs)
{
    if (!Is2(pUnit)) return 0; if (pSearcher == pUnit) return 0;
    if (pUnit->dwUnitType != UNIT_MONSTER or (pUnit->dwAnimMode != 0 && pUnit->dwAnimMode != 12))
    {
        int nDistance = sub_0000000140413030(pSearcher, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit));
        if (nDistance <= pArgs->nDistance)
        {
            int nLife = GetLife(pUnit);
            if (nLife <= sub_0000000140256210((Unit*)pUnit) / 100 * pArgs->nLifePercent)
            {
                pArgs->pTarget = pUnit;
                pArgs->nDistance = nDistance;
            }
        }
    }
    return 0;
}
