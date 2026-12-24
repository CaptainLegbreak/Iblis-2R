struct Hooks_B58DA0
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szName, int nExtra);
    void* pContext;
};
struct Adapter_140AB5FD0;
Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
// 0x0000000140ADEE40
void* sub_0000000140ADEE40(unsigned long long nSize)
{
    Hooks_B58DA0* pHooks = ((Hooks_B58DA0*)sub_0000000140AB5FD0());
    return pHooks->pfnAlloc(pHooks->pContext, nullptr, nSize, 0x10, false, "", 0);
}
