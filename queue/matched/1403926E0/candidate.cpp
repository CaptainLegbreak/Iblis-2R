struct sub_00000001403926E0_Unit
{
    int dwUnitType;                         // 0x00
    char pad0x04[0xD4];
    void* pUnkD8;                           // 0xD8
};

// 0x0000000140363150
void sub_0000000140363150(void* pGame, sub_00000001403926E0_Unit* pUnit);
// 0x00000001402487B0
void sub_00000001402487B0(sub_00000001403926E0_Unit* pUnit, bool bFlag);
// 0x0000000140318D70
void sub_0000000140318D70(void* pUnkD8, sub_00000001403926E0_Unit* pUnit);

// 0x00000001403926E0
void sub_00000001403926E0(void* pGame, sub_00000001403926E0_Unit* pUnit)
{
    sub_0000000140363150(pGame, pUnit);
    sub_00000001402487B0(pUnit, true);
    if (pUnit && pUnit->dwUnitType == 0)
    {
        sub_0000000140318D70(pUnit->pUnkD8, pUnit);
    }
}
