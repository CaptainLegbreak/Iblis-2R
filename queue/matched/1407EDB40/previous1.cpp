extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Entry_1407EDB40
{
    unsigned char aBytes[16];
};

struct Buffer_1407EDB40;

bool sub_00000001407EEC00(Buffer_1407EDB40* pThis, unsigned int nCapacity);   // 0x00000001407EEC00

struct Buffer_1407EDB40
{
    Entry_1407EDB40* pData;        // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 16-byte entries, growing this one when the source is larger.
// 0x00000001407EDB40
Buffer_1407EDB40* sub_00000001407EDB40(Buffer_1407EDB40* pThis, const Buffer_1407EDB40* pOther)
{
    if (pOther != pThis)
    {
        Entry_1407EDB40* pDest = pThis->pData;
        const Entry_1407EDB40* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_00000001407EEC00(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(Entry_1407EDB40));
            }
        }
    }
    return pThis;
}
