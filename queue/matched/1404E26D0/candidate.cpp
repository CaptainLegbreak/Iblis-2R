// The MainMenuLinksPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001404E26D0
{
    EnumType_00000001404E26D0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001404E26D0();   // 0x00000001406657F0
    const void* pVtbl;
};

void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F6CA50[];   // 0x0000000141F6CA50
extern const char g_0000000141737180[];   // 0x0000000141737180

struct MainMenuLinksPanel_00000001404E26D0 : EnumType_00000001404E26D0
{
    MainMenuLinksPanel_00000001404E26D0() : EnumType_00000001404E26D0("MainMenuLinksPanel", ((long long)sub_0000000140665A70((const char*)g_000000014171DF28)), g_0000000141F6CA50)
    {
        pVtbl = g_0000000141737180;
    }
    ~MainMenuLinksPanel_00000001404E26D0()
    {
        pVtbl = g_0000000141737180;
    }
};

// 0x00000001404E26D0
EnumType_00000001404E26D0* sub_00000001404E26D0()
{
    static MainMenuLinksPanel_00000001404E26D0 s_tType;
    return &s_tType;
}
