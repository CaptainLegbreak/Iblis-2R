// The ProgressionVideoHelperWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CAA270
{
    EnumType_0000000140CAA270(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140CAA270();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141C47E20[];   // 0x0000000141C47E20
extern const char g_00000001416AFF68[];   // 0x00000001416AFF68

struct ProgressionVideoHelperWidget_0000000140CAA270 : EnumType_0000000140CAA270
{
    ProgressionVideoHelperWidget_0000000140CAA270() : EnumType_0000000140CAA270("ConsoleLobbyPanel", ((long long)sub_00000001405F6130("Panel")), g_0000000141C47E20)
    {
        pVtbl = g_00000001416AFF68;
    }
    ~ProgressionVideoHelperWidget_0000000140CAA270()
    {
        pVtbl = g_00000001416AFF68;
    }
};

// 0x0000000140CAA270
EnumType_0000000140CAA270* sub_0000000140CAA270()
{
    static ProgressionVideoHelperWidget_0000000140CAA270 s_tType;
    return &s_tType;
}
