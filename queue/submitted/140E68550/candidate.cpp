typedef void (*Apply_0000000140E68550)(void* pTarget, int nId, int nY, int nX, int nValue);
extern Apply_0000000140E68550 g_0000000142622F28;   // 0x0000000142622F28
extern Apply_0000000140E68550 g_0000000142623000;   // 0x0000000142623000

struct Params_0000000140E68550
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    char unk0x08[0x10 - 0x08];
    int nId;                                // 0x10
    char unk0x14[0x38 - 0x14];
    void* pTarget;                          // 0x38
};

// Maps a percentage (at least 20) onto a squared curve and pushes the result through both setters.
// 0x0000000140E68550
void sub_0000000140E68550(Params_0000000140E68550* pParams, int nPercent)
{
    int nClamped = nPercent >= 20 ? nPercent : 20;
    int nScaled = (nClamped - 50) * 10 / 8 + 50;
    int nValue = nScaled * nScaled / 3;
    g_0000000142622F28(pParams->pTarget, pParams->nId, pParams->nY, pParams->nX, nValue);
    g_0000000142623000(pParams->pTarget, pParams->nId, pParams->nY, pParams->nX, nValue);
}
