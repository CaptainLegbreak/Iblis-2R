extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Stream_140E33650
{
    char* pBase;                            // 0x00
    char* pRead;                            // 0x08
    char* pLimit;                           // 0x10
    char* pEnd;                             // 0x18
    char _unk0x20[0x48 - 0x20];
    int nState;                             // 0x48, negative is an error
    int nVersionA;                          // 0x4C
    int nVersionB;                          // 0x50
    unsigned long long nPending;            // 0x58
    char aPending[0x20];                    // 0x60
    unsigned long long nTaken;              // 0x80
};
const char* sub_0000000140E336C0(Stream_140E33650* pStream, const char* pFrom, const char* pEnd);   // 0x0000000140E336C0

// Unpacks one more piece of a packed stream. Up to 16 bytes that may belong to an unfinished item are kept for the next
// piece. Returns false on an error, or when there is more input than the output takes.
// 0x0000000140E33890
bool sub_0000000140E33890(Stream_140E33650* pStream, const char* pFrom, unsigned long long nSize)
{
    const char* pAt = pFrom;
    if (pStream->nState <= 0)
        return pStream->nState == 0;
    const char* const pEnd = pAt + nSize;
    if (pStream->nPending > 0x10)
    {
        pStream->nState = -1;
        return false;
    }
    if (pStream->nPending)
    {
        unsigned long long nTake = sizeof(pStream->aPending) - pStream->nPending;
        if (nTake > nSize)
            nTake = nSize;
        memcpy(pStream->aPending + pStream->nPending, pAt, nTake);
        pStream->nPending += nTake;
        pAt += nTake;
        if (pStream->nPending < 0x10)
            return true;
        const char* const pPendingEnd = pStream->aPending + pStream->nPending;
        const char* const pDone = sub_0000000140E336C0(pStream, pStream->aPending, pPendingEnd - 0x10);
        pStream->nPending = pPendingEnd - pDone;
        pStream->nTaken += pDone - pStream->aPending;
        memcpy(pStream->aPending, pDone, pStream->nPending);
        if (pStream->nState <= 0)
            return pStream->nState == 0;
        if (pAt == pEnd)
            return true;
        if (pStream->nPending > nTake)
        {
            pStream->nState = -1;
            return false;
        }
        pAt -= pStream->nPending;
        pStream->nPending = 0;
    }
    unsigned long long nLeft = pEnd - pAt;
    if (nLeft >= 0x10)
    {
        const char* const pStart = pAt;
        pAt = sub_0000000140E336C0(pStream, pAt, pEnd - 0x10);
        pStream->nTaken += pAt - pStart;
        if (pStream->nState <= 0)
            return pStream->nState == 0;
        nLeft = pEnd - pAt;
        if (nLeft > 0x10)
        {
            pStream->nState = -1;
            return false;
        }
    }
    memcpy(pStream->aPending, pAt, nLeft);
    pStream->nPending = nLeft;
    return true;
}
