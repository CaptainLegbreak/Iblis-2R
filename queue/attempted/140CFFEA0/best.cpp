// The ChronicleUniquesListPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CFFEA0
{
    EnumType_0000000140CFFEA0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CFFEA0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794DB0[];   // 0x0000000141794DB0
extern const char g_0000000141F71318[];   // 0x0000000141F71318
extern const char g_000000014179A310[];   // 0x000000014179A310

struct ChronicleUniquesListPanel_0000000140CFFEA0 : EnumType_0000000140CFFEA0
{
    ChronicleUniquesListPanel_0000000140CFFEA0() : EnumType_0000000140CFFEA0("ChronicleUniquesListPanel", sub_0000000140665A70(g_0000000141794DB0), g_0000000141F71318)
    {
        pVtbl = g_000000014179A310;
    }
    ~ChronicleUniquesListPanel_0000000140CFFEA0()
    {
        pVtbl = g_000000014179A310;
    }
};

// 0x0000000140CFFEA0
EnumType_0000000140CFFEA0* sub_0000000140CFFEA0()
{
    static ChronicleUniquesListPanel_0000000140CFFEA0 s_tType;
    return &s_tType;
}
