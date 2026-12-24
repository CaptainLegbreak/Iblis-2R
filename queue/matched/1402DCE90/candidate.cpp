struct Pos_1402DCE90
{
    long long nOffset;
    long long nState;
};

struct StringBuf_1402DCE90
{
    void* pVtbl;
    char* pReadBegin;                       // 0x08
    char* pReadNext;                        // 0x10
    char* pReadEnd;                         // 0x18
    char* pWriteBegin;                      // 0x20
    char* pWriteNext;                       // 0x28
    char* pWriteEnd;                        // 0x30
    char* pBuffer;                          // 0x38
    unsigned long long nHighWater;          // 0x40
};

// Seeks the read (mode bit 8) and/or write (mode bit 0x10) position; returns -1 when out of range.
// 0x00000001402DCE90
Pos_1402DCE90* sub_00000001402DCE90(StringBuf_1402DCE90* pThis, Pos_1402DCE90* pResult, const Pos_1402DCE90* pPos, int nMode)
{
    unsigned long long nWritten = pThis->pWriteNext - pThis->pWriteBegin;
    if (nWritten > pThis->nHighWater)
    {
        pThis->pBuffer[nWritten] = 0;
        pThis->nHighWater = nWritten;
    }
    if (nMode & 8)
    {
        char* pNew = pThis->pReadBegin + pPos->nOffset;
        if (pNew > pThis->pReadEnd)
        {
            pResult->nOffset = -1;
            return pResult;
        }
        pThis->pReadNext = pNew;
    }
    if (nMode & 0x10)
    {
        char* pNew = pThis->pWriteBegin + pPos->nOffset;
        if (pNew > pThis->pWriteEnd)
        {
            pResult->nOffset = -1;
            return pResult;
        }
        pThis->pWriteNext = pNew;
    }
    auto value = *pPos;
    *pResult = value;
    return pResult;
}
