// The PaladinAuraWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D0E0D0
{
    EnumType_0000000140D0E0D0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D0E0D0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171FA00[];   // 0x000000014171FA00
extern const char g_0000000141F71468[];   // 0x0000000141F71468
extern const char g_000000014179BD90[];   // 0x000000014179BD90

struct PaladinAuraWidget_0000000140D0E0D0 : EnumType_0000000140D0E0D0
{
    PaladinAuraWidget_0000000140D0E0D0() : EnumType_0000000140D0E0D0("PaladinAuraWidget", sub_0000000140665A70(g_000000014171FA00), g_0000000141F71468)
    {
        pVtbl = g_000000014179BD90;
    }
    ~PaladinAuraWidget_0000000140D0E0D0()
    {
        pVtbl = g_000000014179BD90;
    }
};

// 0x0000000140D0E0D0
EnumType_0000000140D0E0D0* sub_0000000140D0E0D0()
{
    static PaladinAuraWidget_0000000140D0E0D0 s_tType;
    return &s_tType;
}
