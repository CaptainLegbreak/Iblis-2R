extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Array_14101A420
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

bool sub_000000014101A300(Array_14101A420* pArray);   // 0x000000014101A300

inline void sub_000000014101A420_SetAll(Array_14101A420* pArray, int nValue)
{
    for (unsigned int i = 0; i < pArray->nCount; ++i)
    {
        *reinterpret_cast<int*>(pArray->pData + i * pArray->nStride) = nValue;
    }
}

// Zeroes the first 32-bit value of every element, unless the array is locked or empty; packed 4-byte arrays use one memset.
// 0x000000014101A420
void sub_000000014101A420(Array_14101A420* pArray)
{
    if (sub_000000014101A300(pArray))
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
        sub_000000014101A420_SetAll(pArray, 0);
    }
}
