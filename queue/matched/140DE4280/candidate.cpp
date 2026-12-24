typedef void (*Apply_0000000140DE4280)(void* pTarget, int nId, int nY, int nX, int nValue);
extern Apply_0000000140DE4280 g_0000000142533508;   // 0x0000000142533508
extern Apply_0000000140DE4280 g_0000000142533538;   // 0x0000000142533538

struct Params_0000000140DE4280
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    char unk0x08[0x10 - 0x08];
    int nId;                                // 0x10
    char unk0x14[0x38 - 0x14];
    void* pTarget;                          // 0x38
};

// Maps a percentage (at least 20) onto a squared curve and pushes the result through both setters.
// 0x0000000140DE4280
void sub_0000000140DE4280(Params_0000000140DE4280* pParams, int nPercent)
{
    int nClamped = nPercent >= 20 ? nPercent : 20;
    int nScaled = (nClamped - 50) * 10 / 8 + 50;
    int nValue = nScaled * nScaled / 3;
    g_0000000142533508(pParams->pTarget, pParams->nId, pParams->nY, pParams->nX, nValue);
    g_0000000142533538(pParams->pTarget, pParams->nId, pParams->nY, pParams->nX, nValue);
}
