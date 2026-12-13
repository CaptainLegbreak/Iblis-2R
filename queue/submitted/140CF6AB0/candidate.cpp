// The LootFilterRenameRuleModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CF6AB0
{
    EnumType_0000000140CF6AB0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CF6AB0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794490[];   // 0x0000000141794490
extern const char g_0000000141F712B8[];   // 0x0000000141F712B8
extern const char g_0000000141799728[];   // 0x0000000141799728

struct LootFilterRenameRuleModal_0000000140CF6AB0 : EnumType_0000000140CF6AB0
{
    LootFilterRenameRuleModal_0000000140CF6AB0() : EnumType_0000000140CF6AB0("LootFilterRenameRuleModal", sub_0000000140665A70(g_0000000141794490), g_0000000141F712B8)
    {
        pVtbl = g_0000000141799728;
    }
    ~LootFilterRenameRuleModal_0000000140CF6AB0()
    {
        pVtbl = g_0000000141799728;
    }
};

// 0x0000000140CF6AB0
EnumType_0000000140CF6AB0* sub_0000000140CF6AB0()
{
    static LootFilterRenameRuleModal_0000000140CF6AB0 s_tType;
    return &s_tType;
}
