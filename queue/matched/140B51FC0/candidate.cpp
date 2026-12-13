struct Registry_140B36D20
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};

Registry_140B36D20* sub_0000000140B2F040();   // 0x0000000140B2F040

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x0000000140B51FC0
void* sub_0000000140B51FC0(void* pUnused, unsigned int nCount, unsigned int nSize)
{
    Registry_140B36D20* pHooks = sub_0000000140B2F040();
    return pHooks->pfnAlloc(pHooks->pContext, nullptr, nCount * nSize, 0x10, false, g_00000001415F6C40, 0);
}
