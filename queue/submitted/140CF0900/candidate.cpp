// The LootFilterNewProfileModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CF0900
{
    EnumType_0000000140CF0900(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CF0900();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794490[];   // 0x0000000141794490
extern const char g_0000000141F71258[];   // 0x0000000141F71258
extern const char g_0000000141799248[];   // 0x0000000141799248

struct LootFilterNewProfileModal_0000000140CF0900 : EnumType_0000000140CF0900
{
    LootFilterNewProfileModal_0000000140CF0900() : EnumType_0000000140CF0900("LootFilterNewProfileModal", sub_0000000140665A70(g_0000000141794490), g_0000000141F71258)
    {
        pVtbl = g_0000000141799248;
    }
    ~LootFilterNewProfileModal_0000000140CF0900()
    {
        pVtbl = g_0000000141799248;
    }
};

// 0x0000000140CF0900
EnumType_0000000140CF0900* sub_0000000140CF0900()
{
    static LootFilterNewProfileModal_0000000140CF0900 s_tType;
    return &s_tType;
}
