struct Hooks_B52010
{
    void* p0;
    void (*pfnRelease)(void* pContext, void* pMemory, const char* szFile, int nLine, bool bFlag, void* pExtra, int nExtra);
    void* pContext;
};

struct Adapter_140B2F040;
Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040

// 0x0000000140B52010
void sub_0000000140B52010(void* pUnused, void* pMemory)
{
    Hooks_B52010* pHooks = ((Hooks_B52010*)sub_0000000140B2F040());
    if (pMemory)
        pHooks->pfnRelease(pHooks->pContext, pMemory, nullptr, 0, false, nullptr, 0);
}
