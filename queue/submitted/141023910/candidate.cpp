typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);

struct StridedArray_141023910
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// 0x0000000141023910
void sub_0000000141023910(StridedArray_141023910* pArray)
{
    if (!pArray->pData || !pArray->nCount)
        return;

    if (pArray->nStride != sizeof(int))
    {
        for (unsigned int i = 0; i < pArray->nCount; ++i)
        {
            *(int*)(pArray->pData + i * pArray->nStride) = 0;
        }
    }
    else
    {
        memset(pArray->pData, 0, pArray->nCount * 4);
    }
}
