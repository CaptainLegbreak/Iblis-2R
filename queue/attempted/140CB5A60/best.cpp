// The LootFilterDeleteRuleModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CB5A60
{
    EnumType_0000000140CB5A60(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CB5A60();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794490[];   // 0x0000000141794490
extern const char g_0000000141F70EF8[];   // 0x0000000141F70EF8
extern const char g_0000000141794A08[];   // 0x0000000141794A08

struct LootFilterDeleteRuleModal_0000000140CB5A60 : EnumType_0000000140CB5A60
{
    LootFilterDeleteRuleModal_0000000140CB5A60() : EnumType_0000000140CB5A60("LootFilterDeleteRuleModal", sub_0000000140665A70(g_0000000141794490), g_0000000141F70EF8)
    {
        pVtbl = g_0000000141794A08;
    }
    ~LootFilterDeleteRuleModal_0000000140CB5A60()
    {
        pVtbl = g_0000000141794A08;
    }
};

// 0x0000000140CB5A60
EnumType_0000000140CB5A60* sub_0000000140CB5A60()
{
    static LootFilterDeleteRuleModal_0000000140CB5A60 s_tType;
    return &s_tType;
}
