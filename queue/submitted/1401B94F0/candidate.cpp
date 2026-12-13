struct Settings_077F30
{
    char pad0[0xC];
    int nFrame;              // 0x0C
    char pad10[8];
    float f18;
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

struct Timing_1401B94F0
{
    char pad0[0x1C];
    unsigned int nFlags;     // 0x1C
    char pad20[4];
    float fDelay;            // 0x24
};

int sub_0000000140291130(void* pSource, Timing_1401B94F0* pTiming, int nFrame);   // 0x0000000140291130

// Looks up the frame for the timing and records the gap to it in 40-frame steps as a delay, flagging the timing when
// the gap is at least one step. True when nothing was found.
// 0x00000001401B94F0
bool sub_00000001401B94F0(void* pSource, void* pUnused, Timing_1401B94F0* pTiming)
{
    int nNow = g_0000000141E11688->nFrame;
    int nFrame = sub_0000000140291130(pSource, pTiming, nNow);
    if (nFrame >= 0 && pTiming)
    {
        int nSteps = (nFrame - nNow) / 40;
        if (nSteps > 0)
            pTiming->nFlags |= 2;
        pTiming->fDelay = static_cast<float>(nSteps);
    }
    return nFrame == -1;
}
