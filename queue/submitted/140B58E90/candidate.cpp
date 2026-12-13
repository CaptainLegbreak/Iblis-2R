struct Registry_140B36D20
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};

Registry_140B36D20* sub_0000000140B2F040();   // 0x0000000140B2F040

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

// Allocates a zeroed array of nCount elements of nSize bytes.
// 0x0000000140B58E90
void* sub_0000000140B58E90(unsigned long long nCount, unsigned long long nSize)
{
    Registry_140B36D20* pHooks = sub_0000000140B2F040();
    void* pMemory = pHooks->pfnAlloc(pHooks->pContext, nullptr, nCount * nSize, 0x10, false, g_00000001415F6C40, 0);
    memset(pMemory, 0, nCount * nSize);
    return pMemory;
}
