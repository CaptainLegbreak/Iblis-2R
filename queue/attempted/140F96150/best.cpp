extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Array_140F96150
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

bool sub_0000000140F96030(Array_140F96150* pArray);   // 0x0000000140F96030

inline void sub_0000000140F96150_SetAll(Array_140F96150* pArray, int nValue)
{
    for (unsigned int i = 0; i < pArray->nCount; ++i)
    {
        *reinterpret_cast<int*>(pArray->pData + i * pArray->nStride) = nValue;
    }
}

// Zeroes the first 32-bit value of every element, unless the array is locked or empty; packed 4-byte arrays use one memset.
// 0x0000000140F96150
void sub_0000000140F96150(Array_140F96150* pArray)
{
    if (sub_0000000140F96030(pArray))
    {
        return;
    }
    if (!pArray->pData || !pArray->nCount)
    {
        return;
    }
    if (pArray->nStride == 4)
    {
        memset(pArray->pData, 0, pArray->nCount * 4);
    }
    else
    {
        sub_0000000140F96150_SetAll(pArray, 0);
    }
}
