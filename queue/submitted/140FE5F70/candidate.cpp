struct Span_140FE5F70
{
    int* pValues;   // +0x00
    int nPad;       // +0x08
    int nCount;     // +0x0C
};

int sub_0000000140FEC500(void* pTarget, void* pSource, int nValue, void* pContext, int nFlags, int nMode, int nKind);   // 0x0000000140FEC500
int sub_0000000140FEC820(void* pTarget, void* pSource, const Span_140FE5F70* pSpan, void* pContext, int nFlags, int nMode, int nKind);   // 0x0000000140FEC820

// 0x0000000140FE5F70
int sub_0000000140FE5F70(void* pContext, void* pTarget, void* pSource, const Span_140FE5F70* pSpan)
{
    if (pSpan->nCount == 0)
    {
        return sub_0000000140FEC500(pTarget, pSource, *pSpan->pValues, pContext, 0, 1, 7);
    }
    return sub_0000000140FEC820(pTarget, pSource, pSpan, pContext, 0, 1, 7);
}
