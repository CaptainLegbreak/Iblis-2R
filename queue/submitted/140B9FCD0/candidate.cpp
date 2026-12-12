struct Inner_140B9FCD0;
struct Ops_140B9FCD0
{
    void* pfn0; void* pfn8; void* pfn10;
    long long (*pfnRead)(void* pContext, Inner_140B9FCD0* pInner, void* pBuffer, unsigned long long nSize);
};
struct Inner_140B9FCD0 { Ops_140B9FCD0* pOps; };
struct Outer_140B9FCD0 { void* p0; Inner_140B9FCD0* pInner; };

// 0x0000000140B9FCD0
long long sub_0000000140B9FCD0(void* pContext, Outer_140B9FCD0* pOuter, void* pBuffer, unsigned long long nSize)
{
    if (!nSize)
        return 0;
    Inner_140B9FCD0* pInner = pOuter->pInner;
    return pInner->pOps->pfnRead(pContext, pInner, pBuffer, nSize);
}
