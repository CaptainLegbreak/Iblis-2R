// The ProgressionVideoHelperWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern const char g_000000014171CB40[];   // 0x000000014171CB40
extern const char g_0000000141F68750[];   // 0x0000000141F68750
extern const char g_000000014171CBF8[];   // 0x000000014171CBF8

struct ProgressionVideoHelperWidget_000000014014D5A0 : EnumType_000000014014D5A0
{
    ProgressionVideoHelperWidget_000000014014D5A0() : EnumType_000000014014D5A0("ProgressionVideoHelperWidget", ((long long)sub_0000000140665A70((const char*)g_000000014171CB40)), g_0000000141F68750)
    {
        pVtbl = g_000000014171CBF8;
    }
    ~ProgressionVideoHelperWidget_000000014014D5A0()
    {
        pVtbl = g_000000014171CBF8;
    }
};

// 0x000000014014D5A0
EnumType_000000014014D5A0* sub_000000014014D5A0()
{
    static ProgressionVideoHelperWidget_000000014014D5A0 s_tType;
    return &s_tType;
}
