// The UKComplianceModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D551C0
{
    EnumType_0000000140D551C0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D551C0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F717C8[];   // 0x0000000141F717C8
extern const char g_000000014179F9E8[];   // 0x000000014179F9E8

struct UKComplianceModal_0000000140D551C0 : EnumType_0000000140D551C0
{
    UKComplianceModal_0000000140D551C0() : EnumType_0000000140D551C0("UKComplianceModal", sub_0000000140665A70(g_000000014171E3B4), g_0000000141F717C8)
    {
        pVtbl = g_000000014179F9E8;
    }
    ~UKComplianceModal_0000000140D551C0()
    {
        pVtbl = g_000000014179F9E8;
    }
};

// 0x0000000140D551C0
EnumType_0000000140D551C0* sub_0000000140D551C0()
{
    static UKComplianceModal_0000000140D551C0 s_tType;
    return &s_tType;
}
