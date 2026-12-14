struct UI;
struct Widget;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
bool sub_0000000140228930(void* pUnused, Widget* pWidget);   // 0x0000000140228930

// 0x00000001402288A0
bool sub_00000001402288A0(Widget* pWidget)
{
    Widget* pExpansion = nullptr;
    Widget* pOriginal = nullptr;
    if (g_0000000141EF6910)
    {
        pExpansion = sub_000000014068FC60(g_0000000141EF6910, "PlayerInventoryExpansionLayout");
        if (g_0000000141EF6910)
            pOriginal = sub_000000014068FC60(g_0000000141EF6910, "PlayerInventoryOriginalLayout");
    }
    return sub_0000000140228930(nullptr, pOriginal) || sub_0000000140228930(nullptr, pExpansion) || sub_0000000140228930(nullptr, pWidget);
}
