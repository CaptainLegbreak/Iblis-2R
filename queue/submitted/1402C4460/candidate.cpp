struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2MonsterControlStrc
{
    char pad00[0x38];
    unsigned short nFlags;                  // 0x38
    char pad3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int nVelocity;                                // 0x68
    int n6C;                                // 0x6C
};
struct D2MonsterDataStrc
{
    char pad00[0x30];
    D2MonsterControlStrc* pControl;         // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                              // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char pad018[0x10C];
    int nFlags;                             // 0x124
    int secondaryFlags;                           // 0x128
    char pad12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char pad160[0x5D];
    unsigned char nVersion;                 // 0x1BD
};

__forceinline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

__forceinline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

__forceinline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

__forceinline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
struct D2GameStrc
{
    char pad0000[0x56F4];
    int aCorpses[60];                       // 0x56F4: the units that lie dead, the oldest first from nCorpse on
    int nCorpse;                            // 0x57E4
};
struct Record_1400670E0
{
    char pad00[0x68];
    short nVelocity;                              // 0x68
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
int sub_000000014024D2D0(D2UnitStrc* pUnit, int bIncludeDead);   // 0x000000014024D2D0
D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x000000014032BC10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001401F79B0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0

__forceinline bool IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    if (pUnit->nFlags & 0x10000)
        return true;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        return UNITS_GetAnimMode(pUnit) == 0 || UNITS_GetAnimMode(pUnit) == 17;
    case 1:
        return UNITS_GetAnimMode(pUnit) == 0 || UNITS_GetAnimMode(pUnit) == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}
// Whether a unit is a corpse that may go: dead, and not one that others still use.
__forceinline bool IsSpentCorpse(D2UnitStrc* pUnit)
{
    if (!IsDead(pUnit))
        return false;
    if (sub_000000014024D2D0(pUnit, 0) && sub_00000001400670E0(pUnit->nVersion, (short)UNITS_GetClassId(pUnit))->nVelocity != 0)
        return false;
    return true;
}
__forceinline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2UnitStrc** const ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    D2UnitStrc* pUnit = *ppList;
    while (pUnit && pUnit->dwUnitId != nUnitId)
        pUnit = pUnit->pListNext;
    return pUnit;
}
__forceinline D2MonsterControlStrc* GetControl(D2UnitStrc* pUnit) { return pUnit->pMonsterData ? pUnit->pMonsterData->pControl : nullptr; }

// Keeps the last sixty monster corpses of a game: puts a new one in the ring and removes the one whose place it takes.
// 0x00000001402C4460
void sub_00000001402C4460(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pGame)
        return;
    D2UnitStrc* const pDead = pUnit;
    if (!IsSpentCorpse(pDead))
        return;
    const int nOldest = pGame->aCorpses[pGame->nCorpse];
    if (nOldest != -1)
    {
        struct Found { D2UnitStrc* pUnit; } found = { FindUnit(pGame, 1, nOldest) };
        D2UnitStrc*& pOldest = found.pUnit;
        if (IsSpentCorpse(pOldest))
        {
            if (UNITS_GetUnitType(pOldest) == 1)
            {
                D2MonsterControlStrc* const pControl = GetControl(pOldest);
                pControl->nVelocity = -1;
                pControl->nFlags &= 0xFFFC;
                pControl->n6C = 1;
                pControl->pGame = pGame;
            }
            sub_00000001401F79B0(UNITS_GetRoom(pOldest), 1, nOldest);
            Remove(pGame, pOldest);
        }
    }
    pGame->aCorpses[pGame->nCorpse] = UNITS_GetUnitId(pUnit);
    pGame->nCorpse = (pGame->nCorpse + 1) % 60;
}
