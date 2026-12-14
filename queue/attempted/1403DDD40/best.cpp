struct Vec4_1403DDD40
{
    int nX;                             // 0x00
    int nY;                             // 0x04
    int nZ;                             // 0x08
    int nW;                             // 0x0C
};

struct Link_1403DDD40
{
    char _unk00[0x38];
    unsigned short wFlags;              // 0x38
};

struct MonsterData_1403DDD40
{
    char _unk00[0x38];
    Link_1403DDD40* pLink;              // 0x38
    char _unk40[0x58];
    Vec4_1403DDD40 tState;              // 0x98
};

struct Unit_1403DDD40
{
    int nUnitType;                      // 0x00
    char _unk04[0x0C];
    MonsterData_1403DDD40* pMonsterData;    // 0x10
};

void sub_00000001403DDBC0(Unit_1403DDD40* pUnit, int nValue);   // 0x00000001403DDBC0
void sub_00000001403DDC40(Unit_1403DDD40* pUnit, int nValue);   // 0x00000001403DDC40
int sub_0000000140255080(int* pKind);   // 0x0000000140255080

static __forceinline MonsterData_1403DDD40* GetMonsterData(Unit_1403DDD40* pUnit)
{
    if (pUnit && pUnit->nUnitType == 1)
        return pUnit->pMonsterData;
    return 0;
}

// Refreshes a monster with its state's last value, applies nValue, then flags its link (bit 8) unless the kind check gives 2.
// 0x00000001403DDD40
void sub_00000001403DDD40(Unit_1403DDD40* pUnit, int nValue)
{
    MonsterData_1403DDD40* pData = GetMonsterData(pUnit);
    if (pData)
    {
        Vec4_1403DDD40 tState = pData->tState;
        sub_00000001403DDBC0(pUnit, tState.nW);
    }
    sub_00000001403DDC40(pUnit, nValue);
    if (pUnit && pUnit->nUnitType == 1 && sub_0000000140255080(&pUnit->nUnitType) != 2)
    {
        pData = GetMonsterData(pUnit);
        if (pData && pData->pLink)
            pData->pLink->wFlags |= 8;
    }
}
