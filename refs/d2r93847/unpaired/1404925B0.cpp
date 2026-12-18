// The game's unit hash slot for a unit type and GUID: the type's 128-entry list (players +0x2230, monsters
// +0x2630, objects +0x2A30, missiles +0x3230, items +0x2E30), indexed by the GUID's low 7 bits; null for other types.

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];                    // +0x2230
    D2UnitStrc* pMonsterList[128];                   // +0x2630
    D2UnitStrc* pObjectList[128];                    // +0x2A30
    D2UnitStrc* pItemList[128];                      // +0x2E30
    D2UnitStrc* pMissileList[128];                   // +0x3230
};

// 0x00000001404925B0
D2UnitStrc** sub_00000001404925B0(int nUnitType, D2GameStrc* pGame, int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 127];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 127];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 127];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 127];
    case 4:
        return &pGame->pItemList[nUnitGUID & 127];
    }
    return nullptr;
}
