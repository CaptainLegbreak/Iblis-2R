extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Entry_1407EDAC0
{
    unsigned char aBytes[12];
};

struct Buffer_1407EDAC0;

bool sub_00000001407EEB60(Buffer_1407EDAC0* pThis, unsigned int nCapacity);   // 0x00000001407EEB60

struct Buffer_1407EDAC0
{
    Entry_1407EDAC0* pData;        // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 12-byte entries, growing this one when the source is larger.
// 0x00000001407EDAC0
Buffer_1407EDAC0* sub_00000001407EDAC0(Buffer_1407EDAC0* pThis, const Buffer_1407EDAC0* pOther)
{
    if (pOther != pThis)
    {
        Entry_1407EDAC0* pDest = pThis->pData;
        const Entry_1407EDAC0* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_00000001407EEB60(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(Entry_1407EDAC0));
            }
        }
    }
    return pThis;
}
