// The ConsoleLobbyPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D2CEE0
{
    EnumType_0000000140D2CEE0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D2CEE0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D37010[];   // 0x0000000141D37010
extern const char g_000000014179D498[];   // 0x000000014179D498

struct ConsoleLobbyPanel_0000000140D2CEE0 : EnumType_0000000140D2CEE0
{
    ConsoleLobbyPanel_0000000140D2CEE0() : EnumType_0000000140D2CEE0("ConsoleLobbyPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D37010)
    {
        pVtbl = g_000000014179D498;
    }
    ~ConsoleLobbyPanel_0000000140D2CEE0()
    {
        pVtbl = g_000000014179D498;
    }
};

// 0x0000000140D2CEE0
EnumType_0000000140D2CEE0* sub_0000000140D2CEE0()
{
    static ConsoleLobbyPanel_0000000140D2CEE0 s_tType;
    return &s_tType;
}
