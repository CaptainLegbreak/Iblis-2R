// The ImbueItemsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001401A27E0
{
    EnumType_00000001401A27E0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001401A27E0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F6C878[];   // 0x0000000141F6C878
extern const char g_000000014171EB80[];   // 0x000000014171EB80

struct ImbueItemsPanel_00000001401A27E0 : EnumType_00000001401A27E0
{
    ImbueItemsPanel_00000001401A27E0() : EnumType_00000001401A27E0("ImbueItemsPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F6C878)
    {
        pVtbl = g_000000014171EB80;
    }
    ~ImbueItemsPanel_00000001401A27E0()
    {
        pVtbl = g_000000014171EB80;
    }
};

// 0x00000001401A27E0
EnumType_00000001401A27E0* sub_00000001401A27E0()
{
    static ImbueItemsPanel_00000001401A27E0 s_tType;
    return &s_tType;
}
