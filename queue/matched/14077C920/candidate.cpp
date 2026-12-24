extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Array_140779330;

bool sub_0000000140779330(Array_140779330* pThis, unsigned int nCapacity);   // 0x0000000140779330

struct Array_140779330
{
    unsigned long long* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 64-bit entries, growing this one when the source is larger.
// 0x000000014077C920
Array_140779330* sub_000000014077C920(Array_140779330* pThis, const Array_140779330* pOther)
{
    if (pOther != pThis)
    {
        unsigned long long* pDest = pThis->pData;
        const unsigned long long* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_0000000140779330(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(unsigned long long));
            }
        }
    }
    return pThis;
}
