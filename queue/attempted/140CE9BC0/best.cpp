// The CharacterStatLevelUpButtonWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CE9BC0
{
    EnumType_0000000140CE9BC0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CE9BC0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171FA18[];   // 0x000000014171FA18
extern const char g_0000000141D35900[];   // 0x0000000141D35900
extern const char g_0000000141798B28[];   // 0x0000000141798B28

struct CharacterStatLevelUpButtonWidget_0000000140CE9BC0 : EnumType_0000000140CE9BC0
{
    CharacterStatLevelUpButtonWidget_0000000140CE9BC0() : EnumType_0000000140CE9BC0("CharacterStatLevelUpButtonWidget", sub_0000000140665A70(g_000000014171FA18), g_0000000141D35900)
    {
        pVtbl = g_0000000141798B28;
    }
    ~CharacterStatLevelUpButtonWidget_0000000140CE9BC0()
    {
        pVtbl = g_0000000141798B28;
    }
};

// 0x0000000140CE9BC0
EnumType_0000000140CE9BC0* sub_0000000140CE9BC0()
{
    static CharacterStatLevelUpButtonWidget_0000000140CE9BC0 s_tType;
    return &s_tType;
}
