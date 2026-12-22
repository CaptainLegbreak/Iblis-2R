struct Span_141024310;
void sub_0000000141024310(Span_141024310* pBuffer);   // 0x0000000141024310

struct Color_141065290
{
    float r, g, b, a;
};
__declspec(align(16))
extern const Color_141065290 g_0000000141825500;   // 0x0000000141825500

struct Desc_141065290
{
    int nKind;                              // 0x00
    int nFormat;                            // 0x04
    Color_141065290 tColor;                 // 0x08
    float fScale;                           // 0x18
    bool bEnabled;                          // 0x1C

    Desc_141065290() {}
};

struct Context_141065290
{
    char unk0x00[0xD0];
    void* pDefault;                         // 0xD0
};
void sub_0000000141062C80(Context_141065290* pContext, Desc_141065290* pDesc);   // 0x0000000141062C80

struct Handler_141065290;
bool sub_00000001410D64A0(Handler_141065290* pHandler, void* pTarget, int nIndex, Span_141024310* pBuffer, void* pArgument);   // 0x00000001410D64A0

struct Owner_141065290
{
    char unk0x000[0x70];
    Context_141065290* pContext;            // 0x070
    char unk0x078[0x88 - 0x78];
    char tHandler[0x280 - 0x88];            // 0x088
    void* pTarget;                          // 0x280
    char unk0x288[0x2A0 - 0x288];
    int nIndex;                             // 0x2A0
};

// Runs the handler on the owner's target; without one, the context is set up (kind 10, format 4, scale 0.3) and its
// default target is used. On failure the buffer is reset.
// 0x0000000141065290
bool sub_0000000141065290(Owner_141065290* pThis, Span_141024310* pBuffer, void* pArgument)
{
    void* pTarget = pThis->pTarget;
    int nIndex = pThis->nIndex;
    if (!pTarget)
    {
        if (!pThis->pContext)
            goto Fail;
        Desc_141065290 tDesc;
        tDesc.nKind = 10;
        tDesc.nFormat = 4;
        tDesc.tColor = g_0000000141825500;
        tDesc.fScale = 0.3f;
        tDesc.bEnabled = true;
        sub_0000000141062C80(pThis->pContext, &tDesc);
        pTarget = pThis->pContext->pDefault;
        nIndex = 0;
        if (!pTarget)
            goto Fail;
    }
    if (sub_00000001410D64A0((Handler_141065290*)pThis->tHandler, pTarget, nIndex, pBuffer, pArgument))
        return true;
Fail:
    sub_0000000141024310(pBuffer);
    return false;
}
