// 0x000000014014C620  resizes a byte array, zero-filling what it adds

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Array_1401048D0
{
    char* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

struct ByteArray_0000000140104860;

void* sub_00000001401048D0(Array_1401048D0* pArray, unsigned long long nRequired);   // 0x00000001401048D0
void sub_0000000140104860(ByteArray_0000000140104860* pArray, unsigned char* pDest);   // 0x0000000140104860

inline void ByteArray_Erase(Array_1401048D0* pArray, char* pFirst, char* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nCount) - pLast;
        memcpy(pFirst, pLast, nTail);
        pArray->nCount = (pFirst - pArray->pData) + nTail;
    }
}

// 0x000000014014C620
void sub_000000014014C620(Array_1401048D0* pArray, unsigned long long nSize)
{
    if (nSize < pArray->nCount)
    {
        ByteArray_Erase(pArray, pArray->pData + nSize, pArray->pData + pArray->nCount);
    }
    else if (nSize > pArray->nCount)
    {
        if (nSize > pArray->nCapacity)
        {
            void* pMemory = sub_00000001401048D0(pArray, nSize);
            sub_0000000140104860(reinterpret_cast<ByteArray_0000000140104860*>(pArray), static_cast<unsigned char*>(pMemory));
            pArray->bNotOwned = 0;
            pArray->pData = static_cast<char*>(pMemory);
        }
        char* pEnd = pArray->pData + pArray->nCount;
        memset(pEnd, 0, (pArray->pData + nSize) - pEnd);
        pArray->nCount = nSize;
    }
}
