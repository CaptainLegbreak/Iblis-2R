// A rule: for a matching mode (0 = any), not excluded, at the given pair of values, set these flags.
struct Rule_1402F7490
{
    int nMode;                              // 0x00
    int nExclude1;                          // 0x04
    int nExclude2;                          // 0x08
    int nFirst;                             // 0x0C
    int nSecond;                            // 0x10
    int nFlags;                             // 0x14
};
extern const Rule_1402F7490 g_00000001417303C0[15];   // 0x00000001417303C0

struct Unit_1402F7490
{
    int dwUnitType;                         // 0x00
    char pad04[0x14];
    int* pFlags;                            // 0x18
    char pad20[0x1D8];
    int nMode;                              // 0x1F8
};

// Sets the flags of each rule that applies to the unit and the pair at aValues[nIndex].
// 0x00000001402F7490
void sub_00000001402F7490(Unit_1402F7490* pUnit, int nIndex, const int* aValues)
{
    if (pUnit->dwUnitType != 3)
        return;
    int* pFlags = pUnit->pFlags;
    for (long long i = 0; i < 15; ++i)
    {
        const Rule_1402F7490& tRule = g_00000001417303C0[i];
        if ((pUnit->nMode == tRule.nMode || !tRule.nMode) && pUnit->nMode != tRule.nExclude1 && pUnit->nMode != tRule.nExclude2
            && aValues[nIndex] == tRule.nFirst && aValues[nIndex + 1] == tRule.nSecond)
            *pFlags |= tRule.nFlags;
    }
}
