struct Adapter_140AB5FD0
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};

Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0

// 0x0000000140AD8060
void* sub_0000000140AD8060(void* pUnused, unsigned int nCount, unsigned int nSize)
{
    Adapter_140AB5FD0* pHooks = sub_0000000140AB5FD0();
    return pHooks->pfnAlloc(pHooks->pContext, nullptr, nCount * nSize, 0x10, false, "", 0);
}
