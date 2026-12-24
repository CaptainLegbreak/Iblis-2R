// The MainMenuLinksPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140495EF0
{
    EnumType_0000000140495EF0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140495EF0();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E7D7D0[];   // 0x0000000141E7D7D0
extern const char g_000000014164A5D8[];   // 0x000000014164A5D8

struct MainMenuLinksPanel_0000000140495EF0 : EnumType_0000000140495EF0
{
    MainMenuLinksPanel_0000000140495EF0() : EnumType_0000000140495EF0("MainMenuLinksPanel", ((long long)sub_00000001405F6130("Panel")), g_0000000141E7D7D0)
    {
        pVtbl = g_000000014164A5D8;
    }
    ~MainMenuLinksPanel_0000000140495EF0()
    {
        pVtbl = g_000000014164A5D8;
    }
};

// 0x0000000140495EF0
EnumType_0000000140495EF0* sub_0000000140495EF0()
{
    static MainMenuLinksPanel_0000000140495EF0 s_tType;
    return &s_tType;
}
