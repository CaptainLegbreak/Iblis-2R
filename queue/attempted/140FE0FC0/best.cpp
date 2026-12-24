struct Span_140FA0040;
void sub_0000000140FA0040(Span_140FA0040* pBuffer);   // 0x0000000140FA0040

struct Color_140FE0FC0
{
    float r, g, b, a;
};
__declspec(align(16))
extern const Color_140FE0FC0 g_0000000141738840;   // 0x0000000141738840

struct Desc_140FE0FC0
{
    int nKind;                              // 0x00
    int nFormat;                            // 0x04
    Color_140FE0FC0 tColor;                 // 0x08
    float fScale;                           // 0x18
    bool bEnabled;                          // 0x1C

    Desc_140FE0FC0() {}
};

struct Context_140FE0FC0
{
    char unk0x00[0xD0];
    void* pDefault;                         // 0xD0
};
void sub_0000000140FDE9B0(Context_140FE0FC0* pContext, Desc_140FE0FC0* pDesc);   // 0x0000000140FDE9B0

struct Handler_140FE0FC0;
bool sub_00000001410521D0(Handler_140FE0FC0* pHandler, void* pTarget, int nIndex, Span_140FA0040* pBuffer, void* pArgument);   // 0x00000001410521D0

struct Owner_140FE0FC0
{
    char unk0x000[0x70];
    Context_140FE0FC0* pContext;            // 0x070
    char unk0x078[0x88 - 0x78];
    char tHandler[0x280 - 0x88];            // 0x088
    void* pTarget;                          // 0x280
    char unk0x288[0x2A0 - 0x288];
    int nIndex;                             // 0x2A0
};

// Runs the handler on the owner's target; without one, the context is set up (kind 10, format 4, scale 0.3) and its
// default target is used. On failure the buffer is reset.
// 0x0000000140FE0FC0
bool sub_0000000140FE0FC0(Owner_140FE0FC0* pThis, Span_140FA0040* pBuffer, void* pArgument)
{
    void* pTarget = pThis->pTarget;
    int nIndex = pThis->nIndex;
    if (!pTarget)
    {
        if (!pThis->pContext)
            goto Fail;
        Desc_140FE0FC0 tDesc;
        tDesc.nKind = 10;
        tDesc.nFormat = 4;
        tDesc.tColor = g_0000000141738840;
        tDesc.fScale = 0.3f;
        tDesc.bEnabled = true;
        sub_0000000140FDE9B0(pThis->pContext, &tDesc);
        pTarget = pThis->pContext->pDefault;
        nIndex = 0;
        if (!pTarget)
            goto Fail;
    }
    if (sub_00000001410521D0((Handler_140FE0FC0*)pThis->tHandler, pTarget, nIndex, pBuffer, pArgument))
        return true;
Fail:
    sub_0000000140FA0040(pBuffer);
    return false;
}
