// Resizes the byte buffer: shrinking erases the tail, growing reserves room and zero-fills the new bytes.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Buffer_1405D5220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

void sub_00000001405D5310(Buffer_1405D5220* pThis, unsigned long long nCapacity);   // 0x00000001405D5310

__forceinline void Erase_1405D5220(Buffer_1405D5220* pThis, char* pFirst, char* pLast)
{
    if (pFirst != pLast)
    {
        char* pEnd = pThis->pData + pThis->nSize;
        unsigned long long nCount = pEnd - pLast;
        memcpy(pFirst, pLast, nCount);
        pThis->nSize = pFirst + nCount - pThis->pData;
    }
}

// 0x00000001405D5220
void sub_00000001405D5220(Buffer_1405D5220* pThis, unsigned long long nSize)
{
    if (nSize < pThis->nSize)
    {
        Erase_1405D5220(pThis, pThis->pData + nSize, pThis->pData + pThis->nSize);
    }
    else if (nSize > pThis->nSize)
    {
        sub_00000001405D5310(pThis, nSize);
        char* pData = pThis->pData;
        char* pEnd = pData + pThis->nSize;
        memset(pEnd, 0, nSize - (pEnd - pData));
        pThis->nSize = nSize;
    }
}
