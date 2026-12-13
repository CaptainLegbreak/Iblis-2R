// The LootFilterTriStateCheckbox enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC2710
{
    EnumType_0000000140CC2710(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC2710();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417451B0[];   // 0x00000001417451B0
extern const char g_0000000141F71018[];   // 0x0000000141F71018
extern const char g_0000000141795C38[];   // 0x0000000141795C38

struct LootFilterTriStateCheckbox_0000000140CC2710 : EnumType_0000000140CC2710
{
    LootFilterTriStateCheckbox_0000000140CC2710() : EnumType_0000000140CC2710("LootFilterTriStateCheckbox", sub_0000000140665A70(g_00000001417451B0), g_0000000141F71018)
    {
        pVtbl = g_0000000141795C38;
    }
    ~LootFilterTriStateCheckbox_0000000140CC2710()
    {
        pVtbl = g_0000000141795C38;
    }
};

// 0x0000000140CC2710
EnumType_0000000140CC2710* sub_0000000140CC2710()
{
    static LootFilterTriStateCheckbox_0000000140CC2710 s_tType;
    return &s_tType;
}
