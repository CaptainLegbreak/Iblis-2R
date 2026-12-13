extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Entry_1407ED940
{
    unsigned char aBytes[3];
};

struct EntryBuffer_1407ED940;

bool sub_00000001407EEAD0(EntryBuffer_1407ED940* pThis, unsigned int nCapacity);   // 0x00000001407EEAD0

struct EntryBuffer_1407ED940
{
    Entry_1407ED940* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 3-byte entries, growing this one when the source is larger.
// 0x00000001407ED940
EntryBuffer_1407ED940* sub_00000001407ED940(EntryBuffer_1407ED940* pThis, const EntryBuffer_1407ED940* pOther)
{
    if (pOther != pThis)
    {
        Entry_1407ED940* pDest = pThis->pData;
        const Entry_1407ED940* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_00000001407EEAD0(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(Entry_1407ED940));
            }
        }
    }
    return pThis;
}
