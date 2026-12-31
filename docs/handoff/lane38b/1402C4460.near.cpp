struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2MonsterControlStrc
{
    char pad00[0x38];
    unsigned short nFlags;                  // 0x38
    char pad3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int n68;                                // 0x68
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
    int nMode;                              // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char pad018[0x10C];
    int nFlags;                             // 0x124
    int nFlagsEx;                           // 0x128
    char pad12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char pad160[0x5D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2GameStrc
{
    char pad0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char pad3630[0x20C4];
    int aCorpses[60];                       // 0x56F4: the units that lie dead, the oldest first from nCorpse on
    int nCorpse;                            // 0x57E4
};
struct Record_1400670E0
{
    char pad00[0x68];
    short n68;                              // 0x68
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
int sub_000000014024D2D0(D2UnitStrc* pUnit, int bIncludeDead);   // 0x000000014024D2D0
D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x000000014032BC10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001401F79B0
void sub_000000014032A3A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0

__forceinline int IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    if (pUnit->nFlags & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->nMode == 0 || pUnit->nMode == 17;
    case 1:
        return pUnit->nMode == 0 || pUnit->nMode == 12;
    }
    if (pUnit->nFlagsEx & 0x4000000)
        return 1;
    return 0;
} 
// Whether a unit is a corpse that may go: dead, and not one that others still use.
__forceinline bool IsSpentCorpse(D2UnitStrc* pUnit)
{
    if (!IsDead(pUnit))
        return false;
    if (sub_000000014024D2D0(pUnit, 0) && sub_00000001400670E0(pUnit->nVersion, (short)pUnit->dwClassId)->n68 != 0)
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
    if (!IsSpentCorpse(pUnit))
        return;
    const int nOldest = pGame->aCorpses[pGame->nCorpse];
    if (nOldest != -1)
    {
        D2UnitStrc* const pOldest = FindUnit(pGame, 1, nOldest);
        if (IsSpentCorpse(pOldest))
        {
            if (pOldest->dwUnitType == 1)
            {
                D2MonsterControlStrc* const pControl = GetControl(pOldest);
                pControl->n68 = -1;
                pControl->nFlags &= 0xFFFC;
                pControl->n6C = 1;
                pControl->pGame = pGame;
            }
            sub_00000001401F79B0(UNITS_GetRoom(pOldest), 1, nOldest);
            sub_000000014032A3A0(pGame, pOldest);
        }
    }
    pGame->aCorpses[pGame->nCorpse] = pUnit->dwUnitId;
    pGame->nCorpse = (pGame->nCorpse + 1) % 60;
}
