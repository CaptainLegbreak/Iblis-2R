// The TableRowWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406BAA70
{
    EnumType_00000001406BAA70(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406BAA70();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171CB40[];   // 0x000000014171CB40
extern const char g_0000000141F6F188[];   // 0x0000000141F6F188
extern const char g_0000000141745578[];   // 0x0000000141745578

struct TableRowWidget_00000001406BAA70 : EnumType_00000001406BAA70
{
    TableRowWidget_00000001406BAA70() : EnumType_00000001406BAA70("TableRowWidget", sub_0000000140665A70(g_000000014171CB40), g_0000000141F6F188)
    {
        pVtbl = g_0000000141745578;
    }
    ~TableRowWidget_00000001406BAA70()
    {
        pVtbl = g_0000000141745578;
    }
};

// 0x00000001406BAA70
EnumType_00000001406BAA70* sub_00000001406BAA70()
{
    static TableRowWidget_00000001406BAA70 s_tType;
    return &s_tType;
}
