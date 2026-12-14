struct Settings_0000000140D5E9C0;
struct sub_0000000140DB38F0_Object;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

void sub_0000000140D81ED0(void* pSettings, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0
void sub_0000000140D9DE00(struct sub_0000000140DD4380_Object* pObject, bool bValue);   // 0x0000000140D9DE00

struct Hook_140DE9DF0
{
    char pad0x00[0x38];
    char tContext[0x78];                                // 0x38
    int (*pfnClose)(void* pContext);                    // 0xB0
};

struct Widget_140DE9DF0
{
    char pad0x000[0x200];
    sub_0000000140DB38F0_Object* pPending;              // 0x200
    char pad0x208[0x5F8 - 0x208];
    Hook_140DE9DF0* pHook;                              // 0x5F8
};

// Asks the attached hook to close first and returns its refusal code; otherwise hides the widget, queues its pending object for release and, when asked, queues the widget itself.
// 0x0000000140DE9DF0
int sub_0000000140DE9DF0(Widget_140DE9DF0* pWidget, bool bRelease)
{
    Hook_140DE9DF0* pHook = pWidget->pHook;
    if (pHook)
    {
        int (*pfnClose)(void* pContext) = pHook->pfnClose;
        int nResult = pfnClose(pHook->tContext);
        if (nResult != 0)
            return nResult;
    }
    sub_0000000140D9DE00((sub_0000000140DD4380_Object*)pWidget, false);
    if (pWidget->pPending)
    {
        sub_0000000140D81ED0(g_0000000141998658->pSettings, pWidget->pPending);
        pWidget->pPending = nullptr;
    }
    if (bRelease)
        sub_0000000140D81ED0(g_0000000141998658->pSettings, (sub_0000000140DB38F0_Object*)pWidget);
    return 0;
}
