struct sub_0000000140CD3FC0_Hooks;
struct sub_0000000140CD3FC0_Hooks
{
    char pad[0x20];
    bool bEnabled;
    char pad2[0xAF];
    void (*pfnNotify)(sub_0000000140CD3FC0_Hooks* pHooks);
};
extern sub_0000000140CD3FC0_Hooks* g_0000000141E759B8;   // 0x0000000141E759B8

// 0x0000000140CD3FC0
int sub_0000000140CD3FC0(void* pUnused, int nCode)
{
    if (nCode == 0)
    {
        sub_0000000140CD3FC0_Hooks* pHooks = g_0000000141E759B8;
        if (pHooks->pfnNotify && pHooks->bEnabled)
            pHooks->pfnNotify(pHooks);
    }
    return 0;
}
