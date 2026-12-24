struct Settings_077F30
{
    char pad0[0xC];
    int nFrame;              // 0x0C
    char pad10[8];
    float f18;
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct Timing_140182060
{
    char pad0[0x1C];
    unsigned int nFlags;     // 0x1C
    char pad20[4];
    float fDelay;            // 0x24
};

int sub_000000014024A1E0(void* pSource, Timing_140182060* pTiming, int nFrame);   // 0x000000014024A1E0

// Looks up the frame for the timing and records the gap to it in 40-frame steps as a delay, flagging the timing when
// the gap is at least one step. True when nothing was found.
// 0x0000000140182060
bool sub_0000000140182060(void* pSource, void* pUnused, Timing_140182060* pTiming)
{
    int nNow = g_0000000141D22448->nFrame;
    int nFrame = sub_000000014024A1E0(pSource, pTiming, nNow);
    if (nFrame >= 0 && pTiming)
    {
        int nSteps = (nFrame - nNow) / 40;
        if (nSteps > 0)
            pTiming->nFlags |= 2;
        pTiming->fDelay = static_cast<float>(nSteps);
    }
    return nFrame == -1;
}
