// The ListWidgetFocusReceiver enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406BD450
{
    EnumType_00000001406BD450(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406BD450();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141F6F1E8[];   // 0x0000000141F6F1E8
extern const char g_0000000141745AD8[];   // 0x0000000141745AD8

struct ListWidgetFocusReceiver_00000001406BD450 : EnumType_00000001406BD450
{
    ListWidgetFocusReceiver_00000001406BD450() : EnumType_00000001406BD450("ListWidgetFocusReceiver", sub_0000000140665A70(g_00000001417215E0), g_0000000141F6F1E8)
    {
        pVtbl = g_0000000141745AD8;
    }
    ~ListWidgetFocusReceiver_00000001406BD450()
    {
        pVtbl = g_0000000141745AD8;
    }
};

// 0x00000001406BD450
EnumType_00000001406BD450* sub_00000001406BD450()
{
    static ListWidgetFocusReceiver_00000001406BD450 s_tType;
    return &s_tType;
}
