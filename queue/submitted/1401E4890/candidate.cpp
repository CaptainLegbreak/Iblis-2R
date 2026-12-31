// Whether an object goes into one of the two inventory layouts, or into the panel given.
struct UI;
struct Widget;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
bool sub_00000001401E4920(void* pUnused, Widget* pWidget);   // 0x00000001401E4920
// iblis: differs the same object under the type this unit uses

inline Widget* GetPanel(const char* szName)
{
    return g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, szName) : nullptr;
}

// 0x00000001401E4890
bool sub_00000001401E4890(Widget* pWidget)
{
    Widget* pExpansion = GetPanel("PlayerInventoryExpansionLayout");
    Widget* pOriginal = GetPanel("PlayerInventoryOriginalLayout");
    return sub_00000001401E4920(nullptr, pOriginal) || sub_00000001401E4920(nullptr, pExpansion) || sub_00000001401E4920(nullptr, pWidget);
}
