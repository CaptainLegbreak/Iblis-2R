struct Pos_140326380
{
    long long nOffset;
    long long nState;
};

struct StringBuf_140326380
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
// 0x0000000140326380
Pos_140326380* sub_0000000140326380(StringBuf_140326380* pThis, Pos_140326380* pResult, const Pos_140326380* pPos, int nMode)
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
