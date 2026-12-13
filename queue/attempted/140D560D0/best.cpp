// The CharacterCreateNamePanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D560D0
{
    EnumType_0000000140D560D0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D560D0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F71888[];   // 0x0000000141F71888
extern const char g_000000014179FD30[];   // 0x000000014179FD30

struct CharacterCreateNamePanel_0000000140D560D0 : EnumType_0000000140D560D0
{
    CharacterCreateNamePanel_0000000140D560D0() : EnumType_0000000140D560D0("CharacterCreateNamePanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F71888)
    {
        pVtbl = g_000000014179FD30;
    }
    ~CharacterCreateNamePanel_0000000140D560D0()
    {
        pVtbl = g_000000014179FD30;
    }
};

// 0x0000000140D560D0
EnumType_0000000140D560D0* sub_0000000140D560D0()
{
    static CharacterCreateNamePanel_0000000140D560D0 s_tType;
    return &s_tType;
}
