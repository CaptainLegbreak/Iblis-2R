// The AccountLinkingModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D4A200
{
    EnumType_0000000140D4A200(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D4A200();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F71708[];   // 0x0000000141F71708
extern const char g_000000014179EED8[];   // 0x000000014179EED8

struct AccountLinkingModal_0000000140D4A200 : EnumType_0000000140D4A200
{
    AccountLinkingModal_0000000140D4A200() : EnumType_0000000140D4A200("AccountLinkingModal", sub_0000000140665A70(g_000000014171E3B4), g_0000000141F71708)
    {
        pVtbl = g_000000014179EED8;
    }
    ~AccountLinkingModal_0000000140D4A200()
    {
        pVtbl = g_000000014179EED8;
    }
};

// 0x0000000140D4A200
EnumType_0000000140D4A200* sub_0000000140D4A200()
{
    static AccountLinkingModal_0000000140D4A200 s_tType;
    return &s_tType;
}
