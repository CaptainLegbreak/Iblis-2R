// The ProgressionVideoHelperWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140C7DA50
{
    EnumType_0000000140C7DA50(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140C7DA50();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E820C8[];   // 0x0000000141E820C8
extern const char g_00000001416ACE88[];   // 0x00000001416ACE88

struct ProgressionVideoHelperWidget_0000000140C7DA50 : EnumType_0000000140C7DA50
{
    ProgressionVideoHelperWidget_0000000140C7DA50() : EnumType_0000000140C7DA50("LootFilterMiscItemPanel", ((long long)sub_00000001405F6130("LootFilterItemPanel")), g_0000000141E820C8)
    {
        pVtbl = g_00000001416ACE88;
    }
    ~ProgressionVideoHelperWidget_0000000140C7DA50()
    {
        pVtbl = g_00000001416ACE88;
    }
};

// 0x0000000140C7DA50
EnumType_0000000140C7DA50* sub_0000000140C7DA50()
{
    static ProgressionVideoHelperWidget_0000000140C7DA50 s_tType;
    return &s_tType;
}
