// The LootFilterImportProfileModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CB3870
{
    EnumType_0000000140CB3870(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CB3870();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794490[];   // 0x0000000141794490
extern const char g_0000000141F70EC8[];   // 0x0000000141F70EC8
extern const char g_00000001417944A8[];   // 0x00000001417944A8

struct LootFilterImportProfileModal_0000000140CB3870 : EnumType_0000000140CB3870
{
    LootFilterImportProfileModal_0000000140CB3870() : EnumType_0000000140CB3870("LootFilterImportProfileModal", sub_0000000140665A70(g_0000000141794490), g_0000000141F70EC8)
    {
        pVtbl = g_00000001417944A8;
    }
    ~LootFilterImportProfileModal_0000000140CB3870()
    {
        pVtbl = g_00000001417944A8;
    }
};

// 0x0000000140CB3870
EnumType_0000000140CB3870* sub_0000000140CB3870()
{
    static LootFilterImportProfileModal_0000000140CB3870 s_tType;
    return &s_tType;
}
