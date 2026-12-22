// The BankPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D28860[];   // 0x0000000141D28860
extern const char g_0000000141720950[];   // 0x0000000141720950

struct BankPanel_00000001401E7940 : EnumType_000000014014D5A0
{
    BankPanel_00000001401E7940() : EnumType_000000014014D5A0("BankPanel", ((long long)sub_0000000140665A70((const char*)g_000000014171DF28)), g_0000000141D28860)
    {
        pVtbl = g_0000000141720950;
    }
    ~BankPanel_00000001401E7940()
    {
        pVtbl = g_0000000141720950;
    }
};

// 0x00000001401E7940
EnumType_000000014014D5A0* sub_00000001401E7940()
{
    static BankPanel_00000001401E7940 s_tType;
    return &s_tType;
}
