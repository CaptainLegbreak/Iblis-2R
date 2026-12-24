struct Array_140A642C0
{
    void* p00;                              // 0x00
    int nSize;                              // 0x08
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
    void** pData;                           // 0x18
};

bool sub_0000000140A49CB0(Array_140A642C0* pArray, int nCapacity, int* pResult);   // 0x0000000140A49CB0

// 0x0000000140A642C0
void sub_0000000140A642C0(Array_140A642C0* pArray, int nSize)
{
    if (nSize < 0)
    {
        return;
    }
    if (nSize > pArray->nSize)
    {
        int nResult = 0;
        if (!sub_0000000140A49CB0(pArray, nSize, &nResult))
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
