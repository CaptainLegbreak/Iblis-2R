struct Settings_0000000140CDA760;
struct sub_0000000140D2F620_Object;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

void sub_0000000140CFDC00(void* pSettings, sub_0000000140D2F620_Object* pObject);   // 0x0000000140CFDC00
void sub_0000000140D19B30(struct sub_0000000140D500B0_Object* pObject, bool bValue);   // 0x0000000140D19B30

struct Hook_140D65B20
{
    char pad0x00[0x38];
    char tContext[0x78];                                // 0x38
    int (*pfnClose)(void* pContext);                    // 0xB0
};

struct Widget_140D65B20
{
    char pad0x000[0x200];
    sub_0000000140D2F620_Object* pPending;              // 0x200
    char pad0x208[0x5F8 - 0x208];
    Hook_140D65B20* pHook;                              // 0x5F8
};

// Asks the attached hook to close first and returns its refusal code; otherwise hides the widget, queues its pending object for release and, when asked, queues the widget itself.
// 0x0000000140D65B20
int sub_0000000140D65B20(Widget_140D65B20* pWidget, bool bRelease)
{
    Hook_140D65B20* pHook = pWidget->pHook;
    if (pHook)
    {
        int (*pfnClose)(void* pContext) = pHook->pfnClose;
        int nResult = pfnClose(pHook->tContext);
        if (nResult != 0)
            return nResult;
    }
    sub_0000000140D19B30((sub_0000000140D500B0_Object*)pWidget, false);
    if (pWidget->pPending)
    {
        sub_0000000140CFDC00(g_00000001418A95B8->pSettings, pWidget->pPending);
        pWidget->pPending = nullptr;
    }
    if (bRelease)
        sub_0000000140CFDC00(g_00000001418A95B8->pSettings, (sub_0000000140D2F620_Object*)pWidget);
    return 0;
}
