void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0

struct IntArray
{
    void* pAllocator;
    int* pFirst;
    int* pLast;
    int* pEnd;
};

// 0x00000001413B2900
void sub_00000001413B2900(IntArray* pArray)
{
    if (pArray->pFirst)
    {
        sub_0000000140752EC0(pArray->pFirst, (pArray->pEnd - pArray->pFirst) * sizeof(int));
        pArray->pFirst = nullptr;
        pArray->pLast = nullptr;
        pArray->pEnd = nullptr;
    }
}
