extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Entry_14077CA20
{
    unsigned char aBytes[16];
};

struct Array_14077DAE0;

bool sub_000000014077DAE0(Array_14077DAE0* pThis, unsigned int nCapacity);   // 0x000000014077DAE0

struct Array_14077DAE0
{
    Entry_14077CA20* pData;        // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 16-byte entries, growing this one when the source is larger.
// 0x000000014077CA20
Array_14077DAE0* sub_000000014077CA20(Array_14077DAE0* pThis, const Array_14077DAE0* pOther)
{
    if (pOther != pThis)
    {
        Entry_14077CA20* pDest = pThis->pData;
        const Entry_14077CA20* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_000000014077DAE0(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(Entry_14077CA20));
            }
        }
    }
    return pThis;
}
