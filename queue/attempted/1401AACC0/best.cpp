struct Unit_1401AACC0;

// One row of the per-value callback table (0x28 bytes); only the callback is used here.
struct Handler_1401AACC0
{
    void (*pfnApply)(Unit_1401AACC0* pUnit, unsigned char nValue, int bFlag);   // 0x00
    char unk0x08[0x28 - 0x08];
};

extern const Handler_1401AACC0 g_000000014171EE88[];   // 0x000000014171EE88

struct MonsterData_1401AACC0
{
    char unk0x00[0x1A];
    unsigned char nFlags1A;                 // 0x1A
    char unk0x1B[0x20 - 0x1B];
    unsigned char nValues[9];               // 0x20
};

struct Unit_1401AACC0
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    MonsterData_1401AACC0* pMonsterData;    // 0x10
};

static inline unsigned char* GetValues_1401AACC0(Unit_1401AACC0* pUnit)
{
    return pUnit->pMonsterData == nullptr ? nullptr : &pUnit->pMonsterData->nValues[0];
}

static inline int GetFlag_1401AACC0(Unit_1401AACC0* pUnit)
{
    return pUnit->pMonsterData == nullptr ? 0 : (pUnit->pMonsterData->nFlags1A >> 3) & 1;
}

// For a monster, runs the table callback for each of its nine values.
// 0x00000001401AACC0
void sub_00000001401AACC0(Unit_1401AACC0* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    unsigned char* pValues = GetValues_1401AACC0(pUnit);
    if (!pValues)
        return;
    const int bFlag = GetFlag_1401AACC0(pUnit);
    for (long long i = 0; i < 9; ++i)
    {
        const unsigned char nValue = pValues[i];
        if (g_000000014171EE88[nValue].pfnApply)
            g_000000014171EE88[nValue].pfnApply(pUnit, nValue, bFlag);
    }
}
