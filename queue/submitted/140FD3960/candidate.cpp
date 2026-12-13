struct Span_140FD3960
{
    void* pData;
    unsigned int nCount;
    unsigned int nStride;
};

struct Desc_140FD3960
{
    Span_140FD3960 tSpan;
    int nFormat;
};

struct Callback_140FD3960
{
    void (*pfnCall)();
    int nAdjust;
};

void sub_0000000140FCAE10();   // 0x0000000140FCAE10
void sub_0000000140FC9CC0(void* pTarget, void* pContext, Desc_140FD3960* pDesc, Callback_140FD3960 tCallback, int nMode);   // 0x0000000140FC9CC0

// 0x0000000140FD3960
void sub_0000000140FD3960(const Span_140FD3960* pSpan, void* pTarget, void* pContext)
{
    Desc_140FD3960 tDesc;
    tDesc.tSpan.pData = pSpan->pData;
    tDesc.tSpan.nCount = pSpan->nCount;
    tDesc.tSpan.nStride = pSpan->nStride;
    tDesc.nFormat = 0x21;
    Callback_140FD3960 tCallback;
    tCallback.pfnCall = sub_0000000140FCAE10;
    tCallback.nAdjust = 0;
    sub_0000000140FC9CC0(pTarget, pContext, &tDesc, tCallback, 3);
}
