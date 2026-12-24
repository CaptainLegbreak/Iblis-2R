extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Entry_14077C7A0
{
    unsigned char aBytes[2];
};

struct Array_14077D920;

bool sub_000000014077D920(Array_14077D920* pArray, unsigned int nCount);   // 0x000000014077D920

struct Array_14077D920
{
    Entry_14077C7A0* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 2-byte entries, growing this one when the source is larger.
// 0x000000014077C7A0
Array_14077D920* sub_000000014077C7A0(Array_14077D920* pThis, const Array_14077D920* pOther)
{
    if (pOther != pThis)
    {
        Entry_14077C7A0* pDest = pThis->pData;
        const Entry_14077C7A0* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_000000014077D920(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(Entry_14077C7A0));
            }
        }
    }
    return pThis;
}
