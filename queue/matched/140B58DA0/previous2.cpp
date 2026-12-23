struct Hooks_B58DA0
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szName, int nExtra);
    void* pContext;
};
struct Adapter_140B2F040;
Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
// 0x0000000140B58DA0
void* sub_0000000140B58DA0(unsigned long long nSize)
{
    Hooks_B58DA0* pHooks = ((Hooks_B58DA0*)sub_0000000140B2F040());
    return pHooks->pfnAlloc(pHooks->pContext, nullptr, nSize, 0x10, false, g_00000001415F6C40, 0);
}
