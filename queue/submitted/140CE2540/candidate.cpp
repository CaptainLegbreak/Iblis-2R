// The LootFilterRenameProfileModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CE2540
{
    EnumType_0000000140CE2540(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CE2540();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794490[];   // 0x0000000141794490
extern const char g_0000000141F711C8[];   // 0x0000000141F711C8
extern const char g_0000000141798578[];   // 0x0000000141798578

struct LootFilterRenameProfileModal_0000000140CE2540 : EnumType_0000000140CE2540
{
    LootFilterRenameProfileModal_0000000140CE2540() : EnumType_0000000140CE2540("LootFilterRenameProfileModal", sub_0000000140665A70(g_0000000141794490), g_0000000141F711C8)
    {
        pVtbl = g_0000000141798578;
    }
    ~LootFilterRenameProfileModal_0000000140CE2540()
    {
        pVtbl = g_0000000141798578;
    }
};

// 0x0000000140CE2540
EnumType_0000000140CE2540* sub_0000000140CE2540()
{
    static LootFilterRenameProfileModal_0000000140CE2540 s_tType;
    return &s_tType;
}
