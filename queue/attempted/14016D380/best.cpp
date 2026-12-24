struct Unit_14016D380;

// One row of the per-value callback table (0x28 bytes); only the callback is used here.
struct Handler_14016D380
{
    void (*pfnApply)(Unit_14016D380* pUnit, unsigned char nValue, int bFlag);   // 0x00
    char unk0x08[0x28 - 0x08];
};

extern const Handler_14016D380 g_000000014171EE88[];   // 0x000000014171EE88

struct MonsterData_14016D380
{
    char unk0x00[0x1A];
    unsigned char nFlags1A;                 // 0x1A
    char unk0x1B[0x20 - 0x1B];
    unsigned char nValues[9];               // 0x20
};

struct Unit_14016D380
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    MonsterData_14016D380* pMonsterData;    // 0x10
};

static inline unsigned char* GetValues_14016D380(Unit_14016D380* pUnit)
{
    return pUnit->pMonsterData == nullptr ? nullptr : &pUnit->pMonsterData->nValues[0];
}

static inline int GetFlag_14016D380(Unit_14016D380* pUnit)
{
    return pUnit->pMonsterData == nullptr ? 0 : (pUnit->pMonsterData->nFlags1A >> 3) & 1;
}

// For a monster, runs the table callback for each of its nine values.
// 0x000000014016D380
void sub_000000014016D380(Unit_14016D380* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    unsigned char* pValues = GetValues_14016D380(pUnit);
    if (!pValues)
        return;
    const int bFlag = GetFlag_14016D380(pUnit);
    for (long long i = 0; i < 9; ++i)
    {
        const unsigned char nValue = pValues[i];
        if (g_000000014171EE88[nValue].pfnApply)
            g_000000014171EE88[nValue].pfnApply(pUnit, nValue, bFlag);
    }
}
