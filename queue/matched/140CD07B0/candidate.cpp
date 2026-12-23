// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern const char g_0000000141F71198[];   // 0x0000000141F71198
extern const char g_00000001417971F8[];   // 0x00000001417971F8

struct MonsterHealthPanel_000000014019F5B0 : EnumType_000000014014D5A0
{
    MonsterHealthPanel_000000014019F5B0() : EnumType_000000014014D5A0("ChronicleCategoryListItem", ((long long)sub_0000000140665A70("ListItemWidget")), g_0000000141F71198)
    {
        pVtbl = g_00000001417971F8;
    }
    ~MonsterHealthPanel_000000014019F5B0()
    {
        pVtbl = g_00000001417971F8;
    }
};

// 0x0000000140CD07B0
EnumType_000000014014D5A0* sub_0000000140CD07B0()
{
    static MonsterHealthPanel_000000014019F5B0 s_tType;
    return &s_tType;
}
