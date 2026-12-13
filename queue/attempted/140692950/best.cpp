// The ConfirmationModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140692950
{
    EnumType_0000000140692950(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140692950();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141D2F640[];   // 0x0000000141D2F640
extern const char g_00000001417413F8[];   // 0x00000001417413F8

struct ConfirmationModal_0000000140692950 : EnumType_0000000140692950
{
    ConfirmationModal_0000000140692950() : EnumType_0000000140692950("ConfirmationModal", sub_0000000140665A70(g_000000014171E3B4), g_0000000141D2F640)
    {
        pVtbl = g_00000001417413F8;
    }
    ~ConfirmationModal_0000000140692950()
    {
        pVtbl = g_00000001417413F8;
    }
};

// 0x0000000140692950
EnumType_0000000140692950* sub_0000000140692950()
{
    static ConfirmationModal_0000000140692950 s_tType;
    return &s_tType;
}
