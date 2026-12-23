// Turns an amount into a level through the step table: the first row whose base is not above the amount decides.
struct Range_00000001400A50B0
{
    int nBase;     // +0x00
    int unk0x04;   // +0x04
    int nStep;     // +0x08
    int nLevel;    // +0x0C
};

extern Range_00000001400A50B0* g_0000000141E119A8;   // 0x0000000141E119A8
extern unsigned long long g_0000000141E119B0;   // 0x0000000141E119B0

// 0x00000001400A50F0
int sub_00000001400A50F0(int nAmount)
{
    Range_00000001400A50B0* pEnd = g_0000000141E119A8 + g_0000000141E119B0;
    for (Range_00000001400A50B0* pStep = g_0000000141E119A8; pStep != pEnd; ++pStep)
    {
        if (pStep->nBase <= nAmount)
            return (nAmount - pStep->nBase) / pStep->nStep + pStep->nLevel;
    }
    return 0;
}
