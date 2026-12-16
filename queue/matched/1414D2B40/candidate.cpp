void* sub_000000014157A9FC(void* pMemory, unsigned long long nSize);   // 0x000000014157A9FC
// iblis: differs realloc: returns the moved block (the verified tree declares it void)

// A growable array of ints: a count at +0x04 and the storage at +0x10.
struct IntArray_1414D2B40
{
    int n00;          // 0x00
    int nCount;       // 0x04
    char pad08[8];
    int* pData;       // 0x10
};

// Grows the array to hold at least nNeeded entries (rounded past the next multiple of 32), zeroing the new entries;
// returns 0, or -2 when the reallocation fails.
// 0x00000001414D2B40
int sub_00000001414D2B40(IntArray_1414D2B40* pArray, int nNeeded)
{
    if (pArray->nCount < nNeeded)
    {
        nNeeded += 64 - nNeeded % 32;
        int* pData = (int*)sub_000000014157A9FC(pArray->pData, (long long)nNeeded * 4);
        if (!pData)
            return -2;
        pArray->pData = pData;
        int i = pArray->nCount;
        pArray->nCount = nNeeded;
        for (; i < pArray->nCount; ++i)
            pArray->pData[i] = 0;
    }
    return 0;
}
