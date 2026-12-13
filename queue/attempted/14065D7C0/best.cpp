// The SaveIndicatorPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014065D7C0
{
    EnumType_000000014065D7C0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014065D7C0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D2C6D0[];   // 0x0000000141D2C6D0
extern const char g_000000014173DAE0[];   // 0x000000014173DAE0

struct SaveIndicatorPanel_000000014065D7C0 : EnumType_000000014065D7C0
{
    SaveIndicatorPanel_000000014065D7C0() : EnumType_000000014065D7C0("SaveIndicatorPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D2C6D0)
    {
        pVtbl = g_000000014173DAE0;
    }
    ~SaveIndicatorPanel_000000014065D7C0()
    {
        pVtbl = g_000000014173DAE0;
    }
};

// 0x000000014065D7C0
EnumType_000000014065D7C0* sub_000000014065D7C0()
{
    static SaveIndicatorPanel_000000014065D7C0 s_tType;
    return &s_tType;
}
