struct Array_140A82E30
{
    void* p00;                              // 0x00
    int nSize;                              // 0x08
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
    int* pData;                             // 0x18
};

bool sub_0000000140A6FA60(Array_140A82E30* pArray, int nCapacity, int* pResult);   // 0x0000000140A6FA60

// 0x0000000140A82E30
void sub_0000000140A82E30(Array_140A82E30* pArray, int nSize)
{
    if (nSize < 0)
    {
        return;
    }
    if (nSize > pArray->nSize)
    {
        int nResult = 0;
        if (!sub_0000000140A6FA60(pArray, nSize, &nResult))
        {
            return;
        }
        for (long long i = pArray->nSize; i < nSize; ++i)
        {
            pArray->pData[i] = 0;
        }
    }
    pArray->nSize = nSize;
}
