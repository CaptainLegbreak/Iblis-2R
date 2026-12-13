void sub_000000014157AA04(void* p); // 0x000000014157AA04
// iblis: differs the original loads the freed pointer into rcx right before this call (other units call it with no argument)

struct IntArray_1414D0360
{
    int nCount;                             // 0x00
    int nUnused04;                          // 0x04
    int nCapacity;                          // 0x08
    int* pData;                             // 0x10
};

// 0x00000001414D0360
void sub_00000001414D0360(IntArray_1414D0360* pArray)
{
    if (pArray->pData)
    {
        for (int i = 0; i < pArray->nCount; ++i)
            pArray->pData[i] = 0;

        sub_000000014157AA04(pArray->pData);
        pArray->pData = nullptr;
        pArray->nCount = 0;
        pArray->nUnused04 = 0;
        pArray->nCapacity = 0;
    }
}
