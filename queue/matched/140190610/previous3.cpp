// The YouDiedModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F6C818[];   // 0x0000000141F6C818
extern const char g_000000014171E520[];   // 0x000000014171E520

struct YouDiedModal_0000000140190610 : EnumType_000000014014D5A0
{
    YouDiedModal_0000000140190610() : EnumType_000000014014D5A0("YouDiedModal", ((long long)sub_0000000140665A70((const char*)g_000000014171E3B4)), g_0000000141F6C818)
    {
        pVtbl = g_000000014171E520;
    }
    ~YouDiedModal_0000000140190610()
    {
        pVtbl = g_000000014171E520;
    }
};

// 0x0000000140190610
EnumType_000000014014D5A0* sub_0000000140190610()
{
    static YouDiedModal_0000000140190610 s_tType;
    return &s_tType;
}
