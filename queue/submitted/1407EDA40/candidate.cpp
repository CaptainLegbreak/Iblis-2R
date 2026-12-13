extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Buffer_1407EDA40;

bool sub_00000001407EA450(Buffer_1407EDA40* pThis, unsigned int nCapacity);   // 0x00000001407EA450

struct Buffer_1407EDA40
{
    unsigned long long* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 64-bit entries, growing this one when the source is larger.
// 0x00000001407EDA40
Buffer_1407EDA40* sub_00000001407EDA40(Buffer_1407EDA40* pThis, const Buffer_1407EDA40* pOther)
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
                    if (!sub_00000001407EA450(pThis, nSize))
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
