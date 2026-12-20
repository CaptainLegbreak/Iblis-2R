// Move-constructs a range of entries into uninitialized storage; the four owned buffers are taken over and the
// source entries are left empty. Returns the end of the destination range.
struct Buffer_00000001408D7600
{
    void* pBegin;                       // 0x00
    void* pEnd;                         // 0x08
};

struct Entry_00000001408D7600
{
    unsigned long long nKey;            // 0x00
    unsigned long long nFlags;          // 0x08
    float aBounds[4];                   // 0x10
    float aColor[4];                    // 0x20
    Buffer_00000001408D7600 aBuffers[4];    // 0x30
};

// 0x00000001408D7600
Entry_00000001408D7600* sub_00000001408D7600(Entry_00000001408D7600* pFirst, Entry_00000001408D7600* pLast,
                                             Entry_00000001408D7600* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->nKey = pFirst->nKey;
        pDest->nFlags = pFirst->nFlags;
        for (int i = 0; i < 4; ++i)
            pDest->aBounds[i] = pFirst->aBounds[i];
        for (int i = 0; i < 4; ++i)
            pDest->aColor[i] = pFirst->aColor[i];
        for (int i = 0; i < 4; ++i)
        {
            pDest->aBuffers[i].pBegin = pFirst->aBuffers[i].pBegin;
            pFirst->aBuffers[i].pBegin = nullptr;
            pDest->aBuffers[i].pEnd = pFirst->aBuffers[i].pEnd;
            pFirst->aBuffers[i].pEnd = nullptr;
        }
    }
    return pDest;
}
