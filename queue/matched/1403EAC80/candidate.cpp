struct sub_00000001403EAC80_Unit
{
    int dwUnitType;                         // 0x00
    char pad0x04[0xD4];
    void* pUnkD8;                           // 0xD8
};

// 0x00000001403AEE60
void sub_00000001403AEE60(void* pGame, sub_00000001403EAC80_Unit* pUnit);
// 0x000000014028F7C0
void sub_000000014028F7C0(sub_00000001403EAC80_Unit* pUnit, bool bFlag);
// 0x00000001403640F0
void sub_00000001403640F0(void* pUnkD8, sub_00000001403EAC80_Unit* pUnit);

// 0x00000001403EAC80
void sub_00000001403EAC80(void* pGame, sub_00000001403EAC80_Unit* pUnit)
{
    sub_00000001403AEE60(pGame, pUnit);
    sub_000000014028F7C0(pUnit, true);
    if (pUnit && pUnit->dwUnitType == 0)
    {
        sub_00000001403640F0(pUnit->pUnkD8, pUnit);
    }
}
