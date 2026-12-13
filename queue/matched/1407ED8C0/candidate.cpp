extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Entry_1407ED8C0
{
    unsigned char aBytes[2];
};

struct EntryBuffer_1407ED8C0;

bool sub_00000001407EEA40(EntryBuffer_1407ED8C0* pThis, unsigned int nCapacity);   // 0x00000001407EEA40

struct EntryBuffer_1407ED8C0
{
    Entry_1407ED8C0* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 2-byte entries, growing this one when the source is larger.
// 0x00000001407ED8C0
EntryBuffer_1407ED8C0* sub_00000001407ED8C0(EntryBuffer_1407ED8C0* pThis, const EntryBuffer_1407ED8C0* pOther)
{
    if (pOther != pThis)
    {
        Entry_1407ED8C0* pDest = pThis->pData;
        const Entry_1407ED8C0* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_00000001407EEA40(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(Entry_1407ED8C0));
            }
        }
    }
    return pThis;
}
