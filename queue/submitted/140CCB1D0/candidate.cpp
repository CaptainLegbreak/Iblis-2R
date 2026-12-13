// The LootFilterCopyRuleModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CCB1D0
{
    EnumType_0000000140CCB1D0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CCB1D0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794490[];   // 0x0000000141794490
extern const char g_0000000141F71168[];   // 0x0000000141F71168
extern const char g_0000000141796CD8[];   // 0x0000000141796CD8

struct LootFilterCopyRuleModal_0000000140CCB1D0 : EnumType_0000000140CCB1D0
{
    LootFilterCopyRuleModal_0000000140CCB1D0() : EnumType_0000000140CCB1D0("LootFilterCopyRuleModal", sub_0000000140665A70(g_0000000141794490), g_0000000141F71168)
    {
        pVtbl = g_0000000141796CD8;
    }
    ~LootFilterCopyRuleModal_0000000140CCB1D0()
    {
        pVtbl = g_0000000141796CD8;
    }
};

// 0x0000000140CCB1D0
EnumType_0000000140CCB1D0* sub_0000000140CCB1D0()
{
    static LootFilterCopyRuleModal_0000000140CCB1D0 s_tType;
    return &s_tType;
}
