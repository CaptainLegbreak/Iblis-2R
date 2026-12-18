struct D2UIMessagePoolStrc;

typedef void* (*D2UIMessagePoolAllocFunc)(D2UIMessagePoolStrc* pPool, long long nSize, int nAlignment);

struct D2UIMessagePoolVTable
{
    void* pReserved0;
    D2UIMessagePoolAllocFunc pfAllocate;
};

struct D2UIMessagePoolStrc
{
    const D2UIMessagePoolVTable* pVTable;            // +0x00
};

D2UIMessagePoolStrc* sub_0000000140846010();   // 0x0000000140846010

// 0x000000014090AB40
void* sub_000000014090AB40(void* pUnused, int nSize)
{
    long long nBytes = nSize;
    D2UIMessagePoolStrc* pPool = sub_0000000140846010();
    D2UIMessagePoolAllocFunc pfAllocate = pPool->pVTable->pfAllocate;
    return pfAllocate(pPool, nBytes, 16);
}
