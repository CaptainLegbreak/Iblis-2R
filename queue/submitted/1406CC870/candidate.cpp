// The ListWidgetFocusRedirector enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406CC870
{
    EnumType_00000001406CC870(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406CC870();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141D32DC0[];   // 0x0000000141D32DC0
extern const char g_0000000141746F30[];   // 0x0000000141746F30

struct ListWidgetFocusRedirector_00000001406CC870 : EnumType_00000001406CC870
{
    ListWidgetFocusRedirector_00000001406CC870() : EnumType_00000001406CC870("ListWidgetFocusRedirector", sub_0000000140665A70(g_00000001417215E0), g_0000000141D32DC0)
    {
        pVtbl = g_0000000141746F30;
    }
    ~ListWidgetFocusRedirector_00000001406CC870()
    {
        pVtbl = g_0000000141746F30;
    }
};

// 0x00000001406CC870
EnumType_00000001406CC870* sub_00000001406CC870()
{
    static ListWidgetFocusRedirector_00000001406CC870 s_tType;
    return &s_tType;
}
