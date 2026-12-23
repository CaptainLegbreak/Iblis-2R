// Weighs up one unit as a target: not itself, not a dead, hidden or untouchable one. Counts those in range and close by,
// and keeps the nearest one, the one with the least life and the nearest player. Always 0: go on to the next unit.
template<class T> __forceinline T ReadOnce(const T& r) { const T n = r; for (int nOnce = 1; nOnce; --nOnce) {} return n; }
template<class T> __forceinline T Snapshot(const T& v) { T r = v; const T& q = r; return q; }
struct StatList;
struct StatRecord;
struct Game;
struct Unit;
struct D2UnitStrc;
struct DynamicPath_1404A2060
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct StaticPath_1404A2060
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct Unit
{
    int type;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    char unk0x010[0x28];
    DynamicPath_1404A2060* pDynamicPath;    // 0x038: a static path for objects, items and tiles
    char unk0x040[0x48];
    StatList* stats;                        // 0x088
    char unk0x090[0x94];
    unsigned int flags;                     // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int GetTotal(StatList* pStats, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int sub_0000000140379B10(Game* pGame, Unit* pUnit, Unit* pTarget, bool b4);   // 0x0000000140379B10
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030

struct Targets_1404A2060
{
    Unit* pNearest;                         // 0x00
    Unit* pNearestPlayer;                   // 0x08
    Unit* pWeakest;                         // 0x10
    int nNearest;                           // 0x18
    int nNearestPlayer;                     // 0x1C
    char unk0x20[0x14];
    int nClose;                             // 0x34
    int nLeastLife;                         // 0x38
    char unk0x3C[0x4];
    int nInRange;                           // 0x40
};

inline int UNITS_GetXPosition(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_1404A2060*)pUnit->pDynamicPath)->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int UNITS_GetYPosition(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_1404A2060*)pUnit->pDynamicPath)->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
inline bool UNITS_IsDead(Unit* pUnit)
{
    switch (ReadOnce(pUnit->type))   // non-original: volatile keeps the read through the first parameter register
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}
inline int STATLIST_GetLife(Unit* pUnit)
{
    if (pUnit->stats)
    {
        StatList* pStats = pUnit->stats;
        StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, 6);
        if (pRecord)
            return GetTotal(pStats, 6 << 16, pRecord);
    }
    return 0;
}

// 0x00000001404A2060
int sub_00000001404A2060(Game* pGame, Unit* pUnit, Unit* pTarget, Targets_1404A2060* pTargets)
{
    if (pUnit == pTarget || !pTarget)
        return 0;
    const unsigned int dwFlags = pTarget->flags;
    if (dwFlags & 0x10000)
        return 0;
    if (UNITS_IsDead(pTarget))
        return 0;
    if (!(dwFlags & 4))
        return 0;
    if (!sub_0000000140379B10(pGame, pUnit, pTarget, true))
        return 0;
    const int nDistance = sub_0000000140413030((D2UnitStrc*)pUnit, UNITS_GetXPosition(pTarget), UNITS_GetYPosition(pTarget));
    if (nDistance > 1024)
        return 0;
    ++pTargets->nInRange;
    if (nDistance <= 225)
        ++pTargets->nClose;
    if (nDistance < pTargets->nNearest)
    {
        pTargets->pNearest = pTarget;
        pTargets->nNearest = nDistance;
    }
    const int nLife = STATLIST_GetLife(pTarget) >> 8;
    if (nLife < pTargets->nLeastLife)
    {
        pTargets->pWeakest = pTarget;
        pTargets->nLeastLife = nLife;
    }
    if (nDistance < pTargets->nNearestPlayer && pTarget->type == 0)
    {
        pTargets->pNearestPlayer = pTarget;
        pTargets->nNearestPlayer = nDistance;
    }
    return 0;
}
