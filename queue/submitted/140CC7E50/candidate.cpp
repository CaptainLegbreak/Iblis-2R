// The LootFilterProfilePanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC7E50
{
    EnumType_0000000140CC7E50(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC7E50();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F71138[];   // 0x0000000141F71138
extern const char g_0000000141796A40[];   // 0x0000000141796A40

struct LootFilterProfilePanel_0000000140CC7E50 : EnumType_0000000140CC7E50
{
    LootFilterProfilePanel_0000000140CC7E50() : EnumType_0000000140CC7E50("LootFilterProfilePanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F71138)
    {
        pVtbl = g_0000000141796A40;
    }
    ~LootFilterProfilePanel_0000000140CC7E50()
    {
        pVtbl = g_0000000141796A40;
    }
};

// 0x0000000140CC7E50
EnumType_0000000140CC7E50* sub_0000000140CC7E50()
{
    static LootFilterProfilePanel_0000000140CC7E50 s_tType;
    return &s_tType;
}
