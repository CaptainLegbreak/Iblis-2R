struct Callback { void* pUnused; void* (*pfn)(void*, int, void*); };
// 0x0000000140257040
void* sub_0000000140257040(Callback* pCallback, void** ppArg, int* pId, void** ppData)
{
    int nId = *pId;
    auto pfn = pCallback->pfn;
    return pfn(*(void***)ppArg, nId, *ppData);
}
