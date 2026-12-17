struct Callback_140257040
{
    void* pUnused;
    void* (*pfn)(void*, int, void*);
};
// 0x0000000140257040
void* sub_0000000140257040(Callback_140257040* pCallback, void** ppArg, int* pId, void** ppData)
{
    auto pfn = pCallback->pfn;
    return pfn(*ppArg, *pId, *ppData);
}
