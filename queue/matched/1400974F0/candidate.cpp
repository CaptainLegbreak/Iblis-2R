// Turns the next level into the amount it needs through the step table, or 0 at the level cap of 100.
struct Range_00000001400947B0
{
    int nBase;     // +0x00
    int unk0x04;   // +0x04
    int nStep;     // +0x08
    int nLevel;    // +0x0C
};

extern Range_00000001400947B0* g_0000000141D22768;   // 0x0000000141D22768
extern unsigned long long g_0000000141D22770;   // 0x0000000141D22770

// 0x00000001400974F0
int sub_00000001400974F0(void* pThis, const int* pLevel)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> int
    {
        if (*pLevel == 100)
            return 0;
        int nLevel = *pLevel + 1;
        Range_00000001400947B0* pEnd = g_0000000141D22768 + g_0000000141D22770;
        for (Range_00000001400947B0* pStep = g_0000000141D22768; pStep != pEnd; ++pStep)
        {
            if (pStep->nLevel <= nLevel)
                return (nLevel - pStep->nLevel) * pStep->nStep + pStep->nBase;
        }
        return 0;
    }();
}
