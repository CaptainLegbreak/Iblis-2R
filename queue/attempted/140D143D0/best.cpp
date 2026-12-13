// The SoundOptionsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D143D0
{
    EnumType_0000000140D143D0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D143D0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417938D0[];   // 0x00000001417938D0
extern const char g_0000000141F71588[];   // 0x0000000141F71588
extern const char g_000000014179CA20[];   // 0x000000014179CA20

struct SoundOptionsPanel_0000000140D143D0 : EnumType_0000000140D143D0
{
    SoundOptionsPanel_0000000140D143D0() : EnumType_0000000140D143D0("SoundOptionsPanel", sub_0000000140665A70(g_00000001417938D0), g_0000000141F71588)
    {
        pVtbl = g_000000014179CA20;
    }
    ~SoundOptionsPanel_0000000140D143D0()
    {
        pVtbl = g_000000014179CA20;
    }
};

// 0x0000000140D143D0
EnumType_0000000140D143D0* sub_0000000140D143D0()
{
    static SoundOptionsPanel_0000000140D143D0 s_tType;
    return &s_tType;
}
