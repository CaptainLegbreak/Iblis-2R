struct D2UnitStrc;

struct Owner_140382CD0
{
    char unk0x00[0x60];
    void* pGame;                            // 0x60
    int nUnitType;                          // 0x68
    int nUnitId;                            // 0x6C
};

struct MonsterData_140382CD0
{
    char unk0x00[0x38];
    Owner_140382CD0* pOwner;                // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    MonsterData_140382CD0* pMonsterData;    // 0x10
};

D2UnitStrc* sub_00000001403772D0(void* pGame, int nUnitId, int nUnitType);   // 0x00000001403772D0
// iblis: differs the result is used here: it returns the unit it finds (the other units ignore it)

// True when pOther is another player, or a monster owned by a player other than pPlayer.
// 0x0000000140382CD0
int sub_0000000140382CD0(D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    if (!pPlayer || !pOther || pPlayer->dwUnitType != 0 || pPlayer == pOther)
        return 0;

    if (pOther->dwUnitType != 0)
    {
        if (pOther->dwUnitType != 1)
            return 0;

        MonsterData_140382CD0* pMonsterData = pOther->pMonsterData;
        if (!pMonsterData)
            return 0;

        Owner_140382CD0* pOwner = pMonsterData->pOwner;
        if (!pOwner || !pOwner->pGame)
            return 0;

        D2UnitStrc* pOwnerUnit = sub_00000001403772D0(pOwner->pGame, pOwner->nUnitId, pOwner->nUnitType);
        if (!pOwnerUnit || pOwnerUnit->dwUnitType != 0 || pOwnerUnit == pPlayer)
            return 0;
    }

    return 1;
}
