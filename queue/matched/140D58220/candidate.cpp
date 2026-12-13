struct sub_0000000140D58220_Hooks;
struct sub_0000000140D58220_Hooks
{
    char pad[0x20];
    bool bEnabled;
    char pad2[0xAF];
    void (*pfnNotify)(sub_0000000140D58220_Hooks* pHooks);
};
extern sub_0000000140D58220_Hooks* g_0000000141F64C28;   // 0x0000000141F64C28

// 0x0000000140D58220
int sub_0000000140D58220(void* pUnused, int nCode)
{
    if (nCode == 0)
    {
        sub_0000000140D58220_Hooks* pHooks = g_0000000141F64C28;
        if (pHooks->pfnNotify && pHooks->bEnabled)
            pHooks->pfnNotify(pHooks);
    }
    return 0;
}
