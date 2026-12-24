extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Array_140789B10
{
    unsigned int* pData;
    unsigned int nCount;
    unsigned int nCapacity;
};

bool sub_00000001407792A0(Array_140789B10* pThis, unsigned int nCapacity);   // 0x00000001407792A0

// 0x0000000140789B10
void sub_0000000140789B10(Array_140789B10* pThis, const Array_140789B10* pOther)
{
    unsigned int* pData = pThis->pData;
    if (pOther->pData != pData)
    {
        pThis->nCount = 0;
        unsigned int nCount;
        if (pOther->pData && (nCount = pOther->nCount) != 0)
        {
            if (nCount > pThis->nCapacity)
            {
                if (!sub_00000001407792A0(pThis, nCount))
                    return;
                pData = pThis->pData;
            }
            pThis->nCount = nCount;
            memcpy(pData, pOther->pData, (unsigned long long)nCount * 4);
        }
    }
}
