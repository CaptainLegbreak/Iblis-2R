struct Path_14040F0C0
{
    char _unk0x00[0x38];
    void* pRoom;                    // 0x38
};

struct Unit_14040F0C0
{
    int nUnitType;                  // 0x00
    char _unk0x04[0x0C];
    Path_14040F0C0* pPath;          // 0x10
    char _unk0x18[0xC0];
    void* pPlayerData;              // 0xD8
};

void sub_000000014037DFF0(unsigned char nFlag, Unit_14040F0C0* pUnit, int nValue, int nMode);   // 0x000000014037DFF0
void sub_00000001403F5EB0(void* pPlayerData, Unit_14040F0C0* pUnit, void* pRoom, int nValue);   // 0x00000001403F5EB0
void sub_0000000140363150(unsigned char nFlag, Unit_14040F0C0* pUnit, int nMode, void* pContext);   // 0x0000000140363150
// iblis: differs the tree declares it with only (pGame, pUnit); this caller passes four arguments and the callee reads r8d

// 0x000000014040F0C0
void sub_000000014040F0C0(unsigned char nFlag, Unit_14040F0C0* pUnit, int nMode, void* pContext)
{
    if (!pUnit)
        return;

    sub_000000014037DFF0(nFlag, pUnit, 1, nMode);
    if (pUnit->nUnitType == 1)
        sub_00000001403F5EB0(pUnit->pPlayerData, pUnit, pUnit->pPath ? pUnit->pPath->pRoom : nullptr, 0);
    sub_0000000140363150(nFlag, pUnit, nMode, pContext);
}
