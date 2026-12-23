struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct MonsterData_14045A950
{
    char p00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
};
struct Linked_14006CB50
{
    char p00[0xF0];
    unsigned char nFlagsF0;                 // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    MonsterData_14045A950* pMonsterData;    // 0x010
    char p18[0x10C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
};
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x0000000140379B10

inline int IsDead(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nId);   // 0x000000014006CB50

inline int CanBeHit(D2GameStrc* pGame, int nId)
{
    const Linked_14006CB50* pRecord = sub_000000014006CB50(pGame->nItemsTxtVersion, nId);
    if (!pRecord)
        return 0;
    return pRecord->nFlagsF0 & 4;

}
inline bool HasTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return (pUnit->pMonsterData->nTypeFlag & nFlag) != 0;
    return 0;
}
inline int GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }

// Whether a curse can land on the target: a living, attackable unit that is an enemy of the caster.
// 0x000000014045A950
int sub_000000014045A950(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!pTarget)
        return 0;
    if (GetUnitType(pTarget) == 1)
    {
        if (!CanBeHit(pGame, pTarget->dwClassId))
            return 0;
        if (HasTypeFlag(pTarget, 0x20))
            return 0;
    }
    if (!(pTarget->dwFlagEx & 4) || !(pTarget->dwFlagEx & 8) || !(pTarget->dwFlagEx & 2) || IsDead(pTarget))
        return 0;
    if (!sub_0000000140379B10(pGame, pUnit, pTarget, true)) return 0; return 1;

}
