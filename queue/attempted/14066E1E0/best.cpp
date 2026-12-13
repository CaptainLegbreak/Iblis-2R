// The Panel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014066E1E0
{
    EnumType_000000014066E1E0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014066E1E0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171CB40[];   // 0x000000014171CB40
extern const char g_0000000141D2DBD0[];   // 0x0000000141D2DBD0
extern const char g_000000014173EA88[];   // 0x000000014173EA88

struct Panel_000000014066E1E0 : EnumType_000000014066E1E0
{
    Panel_000000014066E1E0() : EnumType_000000014066E1E0("Panel", sub_0000000140665A70(g_000000014171CB40), g_0000000141D2DBD0)
    {
        pVtbl = g_000000014173EA88;
    }
    ~Panel_000000014066E1E0()
    {
        pVtbl = g_000000014173EA88;
    }
};

// 0x000000014066E1E0
EnumType_000000014066E1E0* sub_000000014066E1E0()
{
    static Panel_000000014066E1E0 s_tType;
    return &s_tType;
}
