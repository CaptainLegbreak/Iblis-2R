extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct ByteBuffer_1407ED840;

bool sub_00000001407EE9B0(ByteBuffer_1407ED840* pThis, unsigned int nCapacity);   // 0x00000001407EE9B0

struct ByteBuffer_1407ED840
{
    unsigned char* pData;           // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a byte buffer, growing this one when the source is larger.
// 0x00000001407ED840
ByteBuffer_1407ED840* sub_00000001407ED840(ByteBuffer_1407ED840* pThis, const ByteBuffer_1407ED840* pOther)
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
                    if (!sub_00000001407EE9B0(pThis, nSize))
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
