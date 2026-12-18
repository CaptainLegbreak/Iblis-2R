// CUnit.cpp: true when the player is missing or dead (mode 17).

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    int dwUnitId;                                    // +0x08
    int dwAnimMode;                                  // +0x0C
};

D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480

// 0x0000000140099B60
bool sub_0000000140099B60(int nPlayerId)
{
    D2UnitStrc* pPlayer = sub_000000014009A480(nPlayerId);
    if (!pPlayer || pPlayer->dwAnimMode == 17)
    {
        return true;
    }

    return false;
}
