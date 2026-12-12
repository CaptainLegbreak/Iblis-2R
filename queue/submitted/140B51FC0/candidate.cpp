struct Hooks_B51FC0
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};

Hooks_B51FC0* sub_0000000140B2F040();   // 0x0000000140B2F040

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// 0x0000000140B51FC0
void* sub_0000000140B51FC0(void* pUnused, unsigned int nCount, unsigned int nSize)
{
    Hooks_B51FC0* pHooks = sub_0000000140B2F040();
    return pHooks->pfnAlloc(pHooks->pContext, nullptr, nCount * nSize, 0x10, false, g_00000001415F6C40, 0);
}
