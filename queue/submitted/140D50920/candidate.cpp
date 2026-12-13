// The JoinGamePanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D50920
{
    EnumType_0000000140D50920(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D50920();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D37E50[];   // 0x0000000141D37E50
extern const char g_000000014179F8E8[];   // 0x000000014179F8E8

struct JoinGamePanel_0000000140D50920 : EnumType_0000000140D50920
{
    JoinGamePanel_0000000140D50920() : EnumType_0000000140D50920("JoinGamePanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D37E50)
    {
        pVtbl = g_000000014179F8E8;
    }
    ~JoinGamePanel_0000000140D50920()
    {
        pVtbl = g_000000014179F8E8;
    }
};

// 0x0000000140D50920
EnumType_0000000140D50920* sub_0000000140D50920()
{
    static JoinGamePanel_0000000140D50920 s_tType;
    return &s_tType;
}
