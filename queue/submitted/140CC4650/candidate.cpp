// The OnlineGameOptionsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC4650
{
    EnumType_0000000140CC4650(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC4650();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417938D0[];   // 0x00000001417938D0
extern const char g_0000000141F710D8[];   // 0x0000000141F710D8
extern const char g_00000001417962E0[];   // 0x00000001417962E0

struct OnlineGameOptionsPanel_0000000140CC4650 : EnumType_0000000140CC4650
{
    OnlineGameOptionsPanel_0000000140CC4650() : EnumType_0000000140CC4650("OnlineGameOptionsPanel", sub_0000000140665A70(g_00000001417938D0), g_0000000141F710D8)
    {
        pVtbl = g_00000001417962E0;
    }
    ~OnlineGameOptionsPanel_0000000140CC4650()
    {
        pVtbl = g_00000001417962E0;
    }
};

// 0x0000000140CC4650
EnumType_0000000140CC4650* sub_0000000140CC4650()
{
    static OnlineGameOptionsPanel_0000000140CC4650 s_tType;
    return &s_tType;
}
