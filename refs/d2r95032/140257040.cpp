struct Callback { void* pUnused; void* (*pfn)(void*, int, void*); };
// 0x0000000140257040
void* sub_0000000140257040(Callback* pCallback, void** ppArg, int* pId, void** ppData)
{
    auto pfn = pCallback->pfn;
    auto value1 = *pId;
    int nId = value1;
    auto value2 = *(void***)ppArg;
    return pfn(value2, nId, *ppData);
}
