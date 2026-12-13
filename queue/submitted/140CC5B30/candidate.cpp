// The LootFilterDeleteProfileModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC5B30
{
    EnumType_0000000140CC5B30(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC5B30();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794490[];   // 0x0000000141794490
extern const char g_0000000141F71108[];   // 0x0000000141F71108
extern const char g_0000000141796538[];   // 0x0000000141796538

struct LootFilterDeleteProfileModal_0000000140CC5B30 : EnumType_0000000140CC5B30
{
    LootFilterDeleteProfileModal_0000000140CC5B30() : EnumType_0000000140CC5B30("LootFilterDeleteProfileModal", sub_0000000140665A70(g_0000000141794490), g_0000000141F71108)
    {
        pVtbl = g_0000000141796538;
    }
    ~LootFilterDeleteProfileModal_0000000140CC5B30()
    {
        pVtbl = g_0000000141796538;
    }
};

// 0x0000000140CC5B30
EnumType_0000000140CC5B30* sub_0000000140CC5B30()
{
    static LootFilterDeleteProfileModal_0000000140CC5B30 s_tType;
    return &s_tType;
}
