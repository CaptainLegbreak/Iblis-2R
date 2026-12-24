struct Span_140F61CA0
{
    int* pValues;   // +0x00
    int nPad;       // +0x08
    int nCount;     // +0x0C
};

int sub_0000000140F68230(void* pTarget, void* pSource, int nValue, void* pContext, int nFlags, int nMode, int nKind);   // 0x0000000140F68230
int sub_0000000140F68550(void* pTarget, void* pSource, const Span_140F61CA0* pSpan, void* pContext, int nFlags, int nMode, int nKind);   // 0x0000000140F68550

// 0x0000000140F61CA0
int sub_0000000140F61CA0(void* pContext, void* pTarget, void* pSource, const Span_140F61CA0* pSpan)
{
    if (pSpan->nCount == 0)
    {
        return sub_0000000140F68230(pTarget, pSource, *pSpan->pValues, pContext, 0, 1, 7);
    }
    return sub_0000000140F68550(pTarget, pSource, pSpan, pContext, 0, 1, 7);
}
