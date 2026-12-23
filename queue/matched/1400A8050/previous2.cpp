// Turns the next level into the amount it needs through the step table, or 0 at the level cap of 100.
struct Range_00000001400A50B0
{
    int nBase;     // +0x00
    int unk0x04;   // +0x04
    int nStep;     // +0x08
    int nLevel;    // +0x0C
};

extern Range_00000001400A50B0* g_0000000141E119A8;   // 0x0000000141E119A8
// iblis: differs this unit's own view of the types; same registers and sizes
extern unsigned long long g_0000000141E119B0;   // 0x0000000141E119B0

// 0x00000001400A8050
int sub_00000001400A8050(void* pThis, const int* pLevel)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> int
    {
        if (*pLevel == 100)
            return 0;
        int nLevel = *pLevel + 1;
        Range_00000001400A50B0* pEnd = g_0000000141E119A8 + g_0000000141E119B0;
        for (Range_00000001400A50B0* pStep = g_0000000141E119A8; pStep != pEnd; ++pStep)
        {
            if (pStep->nLevel <= nLevel)
                return (nLevel - pStep->nLevel) * pStep->nStep + pStep->nBase;
        }
        return 0;
    }();
}
