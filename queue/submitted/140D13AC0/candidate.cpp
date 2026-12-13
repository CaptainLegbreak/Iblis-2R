// The EndGameTimerPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D13AC0
{
    EnumType_0000000140D13AC0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D13AC0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D36CE0[];   // 0x0000000141D36CE0
extern const char g_000000014179C7A0[];   // 0x000000014179C7A0

struct EndGameTimerPanel_0000000140D13AC0 : EnumType_0000000140D13AC0
{
    EndGameTimerPanel_0000000140D13AC0() : EnumType_0000000140D13AC0("EndGameTimerPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D36CE0)
    {
        pVtbl = g_000000014179C7A0;
    }
    ~EndGameTimerPanel_0000000140D13AC0()
    {
        pVtbl = g_000000014179C7A0;
    }
};

// 0x0000000140D13AC0
EnumType_0000000140D13AC0* sub_0000000140D13AC0()
{
    static EndGameTimerPanel_0000000140D13AC0 s_tType;
    return &s_tType;
}
