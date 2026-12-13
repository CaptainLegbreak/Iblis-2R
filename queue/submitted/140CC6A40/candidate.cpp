// The ChronicleRewardsPanelEntry enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC6A40
{
    EnumType_0000000140CC6A40(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC6A40();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141D34610[];   // 0x0000000141D34610
extern const char g_00000001417968C8[];   // 0x00000001417968C8

struct ChronicleRewardsPanelEntry_0000000140CC6A40 : EnumType_0000000140CC6A40
{
    ChronicleRewardsPanelEntry_0000000140CC6A40() : EnumType_0000000140CC6A40("ChronicleRewardsPanelEntry", sub_0000000140665A70(g_00000001417215E0), g_0000000141D34610)
    {
        pVtbl = g_00000001417968C8;
    }
    ~ChronicleRewardsPanelEntry_0000000140CC6A40()
    {
        pVtbl = g_00000001417968C8;
    }
};

// 0x0000000140CC6A40
EnumType_0000000140CC6A40* sub_0000000140CC6A40()
{
    static ChronicleRewardsPanelEntry_0000000140CC6A40 s_tType;
    return &s_tType;
}
