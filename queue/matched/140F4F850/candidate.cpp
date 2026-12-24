struct Span_140F4F850
{
    void* pData;
    unsigned int nCount;
    unsigned int nStride;
};

struct Desc_140F4F850
{
    Span_140F4F850 tSpan;
    int nFormat;
};

struct Callback_140F4F850
{
    void (*pfnCall)();
    int nAdjust;
};

void sub_0000000140F46B40();   // 0x0000000140F46B40
void sub_0000000140F459F0(void* pTarget, void* pContext, Desc_140F4F850* pDesc, Callback_140F4F850 tCallback, int nMode);   // 0x0000000140F459F0

// 0x0000000140F4F850
void sub_0000000140F4F850(const Span_140F4F850* pSpan, void* pTarget, void* pContext)
{
    Desc_140F4F850 tDesc;
    tDesc.tSpan.pData = pSpan->pData;
    tDesc.tSpan.nCount = pSpan->nCount;
    tDesc.tSpan.nStride = pSpan->nStride;
    tDesc.nFormat = 0x21;
    Callback_140F4F850 tCallback;
    tCallback.pfnCall = sub_0000000140F46B40;
    tCallback.nAdjust = 0;
    sub_0000000140F459F0(pTarget, pContext, &tDesc, tCallback, 5);
}
