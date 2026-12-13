// The SettingsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CF3040
{
    EnumType_0000000140CF3040(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CF3040();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417938D0[];   // 0x00000001417938D0
extern const char g_0000000141F71288[];   // 0x0000000141F71288
extern const char g_0000000141799640[];   // 0x0000000141799640

struct SettingsPanel_0000000140CF3040 : EnumType_0000000140CF3040
{
    SettingsPanel_0000000140CF3040() : EnumType_0000000140CF3040("SettingsPanel", sub_0000000140665A70(g_00000001417938D0), g_0000000141F71288)
    {
        pVtbl = g_0000000141799640;
    }
    ~SettingsPanel_0000000140CF3040()
    {
        pVtbl = g_0000000141799640;
    }
};

// 0x0000000140CF3040
EnumType_0000000140CF3040* sub_0000000140CF3040()
{
    static SettingsPanel_0000000140CF3040 s_tType;
    return &s_tType;
}
