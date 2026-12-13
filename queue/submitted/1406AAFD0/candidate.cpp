// The KoreaComplianceMessageModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406AAFD0
{
    EnumType_00000001406AAFD0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406AAFD0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F6F158[];   // 0x0000000141F6F158
extern const char g_0000000141744420[];   // 0x0000000141744420

struct KoreaComplianceMessageModal_00000001406AAFD0 : EnumType_00000001406AAFD0
{
    KoreaComplianceMessageModal_00000001406AAFD0() : EnumType_00000001406AAFD0("KoreaComplianceMessageModal", sub_0000000140665A70(g_000000014171DF28), g_0000000141F6F158)
    {
        pVtbl = g_0000000141744420;
    }
    ~KoreaComplianceMessageModal_00000001406AAFD0()
    {
        pVtbl = g_0000000141744420;
    }
};

// 0x00000001406AAFD0
EnumType_00000001406AAFD0* sub_00000001406AAFD0()
{
    static KoreaComplianceMessageModal_00000001406AAFD0 s_tType;
    return &s_tType;
}
