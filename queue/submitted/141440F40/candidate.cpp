void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90

struct IntArray
{
    void* pAllocator;
    int* pFirst;
    int* pLast;
    int* pEnd;
};

// 0x0000000141440F40
void sub_0000000141440F40(IntArray* pArray)
{
    if (pArray->pFirst)
    {
        sub_00000001407C3A90(pArray->pFirst, (pArray->pEnd - pArray->pFirst) * sizeof(int));
        pArray->pFirst = nullptr;
        pArray->pLast = nullptr;
        pArray->pEnd = nullptr;
    }
}
