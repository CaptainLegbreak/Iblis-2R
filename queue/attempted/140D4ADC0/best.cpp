// The RenameCharacterModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D4ADC0
{
    EnumType_0000000140D4ADC0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D4ADC0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F71738[];   // 0x0000000141F71738
extern const char g_000000014179EFB0[];   // 0x000000014179EFB0

struct RenameCharacterModal_0000000140D4ADC0 : EnumType_0000000140D4ADC0
{
    RenameCharacterModal_0000000140D4ADC0() : EnumType_0000000140D4ADC0("RenameCharacterModal", sub_0000000140665A70(g_000000014171E3B4), g_0000000141F71738)
    {
        pVtbl = g_000000014179EFB0;
    }
    ~RenameCharacterModal_0000000140D4ADC0()
    {
        pVtbl = g_000000014179EFB0;
    }
};

// 0x0000000140D4ADC0
EnumType_0000000140D4ADC0* sub_0000000140D4ADC0()
{
    static RenameCharacterModal_0000000140D4ADC0 s_tType;
    return &s_tType;
}
