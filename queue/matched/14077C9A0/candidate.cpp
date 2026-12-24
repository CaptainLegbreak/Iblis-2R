extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Entry_14077C9A0
{
    unsigned char aBytes[12];
};

struct Buffer_14077C9A0;

bool sub_000000014077DA40(Buffer_14077C9A0* pThis, unsigned int nCapacity);   // 0x000000014077DA40

struct Buffer_14077C9A0
{
    Entry_14077C9A0* pData;        // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 12-byte entries, growing this one when the source is larger.
// 0x000000014077C9A0
Buffer_14077C9A0* sub_000000014077C9A0(Buffer_14077C9A0* pThis, const Buffer_14077C9A0* pOther)
{
    if (pOther != pThis)
    {
        Entry_14077C9A0* pDest = pThis->pData;
        const Entry_14077C9A0* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_000000014077DA40(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(Entry_14077C9A0));
            }
        }
    }
    return pThis;
}
