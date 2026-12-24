struct Hooks_B58DE0
{
    void* p0;
    void (*pfnRelease)(void* pContext, void* pMemory, const char* szFile, int nLine, bool bFlag, void* pExtra, int nExtra);
    void* pContext;
};

struct Adapter_140AB5FD0;
Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0

// 0x0000000140ADEE80
void sub_0000000140ADEE80(void* pMemory)
{
    Hooks_B58DE0* pHooks = ((Hooks_B58DE0*)sub_0000000140AB5FD0());
    if (pMemory)
        pHooks->pfnRelease(pHooks->pContext, pMemory, nullptr, 0, false, nullptr, 0);
}
