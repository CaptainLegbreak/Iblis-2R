struct Inner_140B25D60;
struct Ops_140B25D60
{
    void* pfn0; void* pfn8; void* pfn10;
    long long (*pfnRead)(void* pContext, Inner_140B25D60* pInner, void* pBuffer, unsigned long long nSize);
};
struct Inner_140B25D60 { Ops_140B25D60* pOps; };
struct Outer_140B25D60 { void* p0; Inner_140B25D60* pInner; };

// 0x0000000140B25D60
long long sub_0000000140B25D60(void* pContext, Outer_140B25D60* pOuter, void* pBuffer, unsigned long long nSize)
{
    if (!nSize)
        return 0;
    Inner_140B25D60* pInner = pOuter->pInner;
    return pInner->pOps->pfnRead(pContext, pInner, pBuffer, nSize);
}
