extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct ByteBuffer_14077C720;

bool sub_000000014077D890(ByteBuffer_14077C720* pThis, unsigned int nCapacity);   // 0x000000014077D890

struct ByteBuffer_14077C720
{
    unsigned char* pData;           // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a byte buffer, growing this one when the source is larger.
// 0x000000014077C720
ByteBuffer_14077C720* sub_000000014077C720(ByteBuffer_14077C720* pThis, const ByteBuffer_14077C720* pOther)
{
    if (pOther != pThis)
    {
        unsigned char* pDest = pThis->pData;
        const unsigned char* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_000000014077D890(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize);
            }
        }
    }
    return pThis;
}
