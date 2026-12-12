// Zeroes every element of an array of records; 16-byte records are cleared in one memset.
extern "C" void* memset(void* pDst, int nValue, unsigned long long nSize);

struct Block_0000000141017250
{
    char aBytes[16];
};

struct Array_0000000141017250
{
    char* pData;
    unsigned int nCount;    // 0x08
    unsigned int nStride;   // 0x0C
};

// 0x0000000141017250
void sub_0000000141017250(Array_0000000141017250* pArray)
{
    if (!pArray->pData || !pArray->nCount)
        return;
    if (pArray->nStride != 16)
    {
        Block_0000000141017250 tZero = {};
        for (unsigned int i = 0; i < pArray->nCount; ++i)
            *(Block_0000000141017250*)(pArray->pData + i * pArray->nStride) = tZero;
        return;
    }
    memset(pArray->pData, 0, pArray->nCount * 16);
}
