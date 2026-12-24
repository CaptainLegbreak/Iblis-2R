struct Span_140F4F770
{
    void* pData;
    unsigned int nCount;
    unsigned int nStride;
};

struct Desc_140F4F770
{
    Span_140F4F770 tSpan;
    int nFormat;
};

struct Callback_140F4F770
{
    void (*pfnCall)();
    int nAdjust;
};

void sub_0000000140F46B40();   // 0x0000000140F46B40
void sub_0000000140F459F0(void* pTarget, void* pContext, Desc_140F4F770* pDesc, Callback_140F4F770 tCallback, int nMode);   // 0x0000000140F459F0

// 0x0000000140F4F770
void sub_0000000140F4F770(const Span_140F4F770* pSpan, void* pTarget, void* pContext)
{
    Desc_140F4F770 tDesc;
    tDesc.tSpan.pData = pSpan->pData;
    tDesc.tSpan.nCount = pSpan->nCount;
    tDesc.tSpan.nStride = pSpan->nStride;
    tDesc.nFormat = 0x21;
    Callback_140F4F770 tCallback;
    tCallback.pfnCall = sub_0000000140F46B40;
    tCallback.nAdjust = 0;
    sub_0000000140F459F0(pTarget, pContext, &tDesc, tCallback, 4);
}
