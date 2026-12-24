struct UI;
struct Widget;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
bool sub_00000001401E4920(void* pUnused, Widget* pWidget);   // 0x00000001401E4920

// 0x00000001401E4890
bool sub_00000001401E4890(Widget* pWidget)
{
    Widget* pExpansion = nullptr;
    Widget* pOriginal = nullptr;
    if (g_0000000141E076A8)
    {
        pExpansion = sub_0000000140620140(g_0000000141E076A8, "PlayerInventoryExpansionLayout");
        if (g_0000000141E076A8)
            pOriginal = sub_0000000140620140(g_0000000141E076A8, "PlayerInventoryOriginalLayout");
    }
    return sub_00000001401E4920(nullptr, pOriginal) || sub_00000001401E4920(nullptr, pExpansion) || sub_00000001401E4920(nullptr, pWidget);
}
