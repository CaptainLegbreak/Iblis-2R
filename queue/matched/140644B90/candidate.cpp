// Resizes the byte buffer: shrinking erases the tail, growing reserves room and zero-fills the new bytes.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Buffer_140644B90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

void sub_0000000140644C80(Buffer_140644B90* pThis, unsigned long long nCapacity);   // 0x0000000140644C80

__forceinline void Erase_140644B90(Buffer_140644B90* pThis, char* pFirst, char* pLast)
{
    if (pFirst != pLast)
    {
        char* pEnd = pThis->pData + pThis->nSize;
        unsigned long long nCount = pEnd - pLast;
        memcpy(pFirst, pLast, nCount);
        pThis->nSize = pFirst + nCount - pThis->pData;
    }
}

// 0x0000000140644B90
void sub_0000000140644B90(Buffer_140644B90* pThis, unsigned long long nSize)
{
    if (nSize < pThis->nSize)
    {
        Erase_140644B90(pThis, pThis->pData + nSize, pThis->pData + pThis->nSize);
    }
    else if (nSize > pThis->nSize)
    {
        sub_0000000140644C80(pThis, nSize);
        char* pData = pThis->pData;
        char* pEnd = pData + pThis->nSize;
        memset(pEnd, 0, nSize - (pEnd - pData));
        pThis->nSize = nSize;
    }
}
