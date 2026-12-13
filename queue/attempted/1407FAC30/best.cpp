extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Array_1407FAC30
{
    unsigned int* pData;
    unsigned int nCount;
    unsigned int nCapacity;
};

bool sub_00000001407EA3C0(Array_1407FAC30* pThis, unsigned int nCapacity);   // 0x00000001407EA3C0

// 0x00000001407FAC30
void sub_00000001407FAC30(Array_1407FAC30* pThis, const Array_1407FAC30* pOther)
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
                if (!sub_00000001407EA3C0(pThis, nCount))
                    return;
                pData = pThis->pData;
            }
            pThis->nCount = nCount;
            memcpy(pData, pOther->pData, (unsigned long long)nCount * 4);
        }
    }
}
