void sub_00000001414E8158(void* p); // 0x00000001414E8158
// iblis: differs the original loads the freed pointer into rcx right before this call (other units call it with no argument)

struct IntArray_141441D30
{
    int nCount;                             // 0x00
    int nUnused04;                          // 0x04
    int nCapacity;                          // 0x08
    int* pData;                             // 0x10
};

// 0x0000000141441D30
void sub_0000000141441D30(IntArray_141441D30* pArray)
{
    if (pArray->pData)
    {
        for (int i = 0; i < pArray->nCount; ++i)
            pArray->pData[i] = 0;

        sub_00000001414E8158(pArray->pData);
        pArray->pData = nullptr;
        pArray->nCount = 0;
        pArray->nUnused04 = 0;
        pArray->nCapacity = 0;
    }
}
