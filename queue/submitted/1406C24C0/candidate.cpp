// The ClickCatcherWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406C24C0
{
    EnumType_00000001406C24C0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406C24C0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141F6F218[];   // 0x0000000141F6F218
extern const char g_0000000141746120[];   // 0x0000000141746120

struct ClickCatcherWidget_00000001406C24C0 : EnumType_00000001406C24C0
{
    ClickCatcherWidget_00000001406C24C0() : EnumType_00000001406C24C0("ClickCatcherWidget", sub_0000000140665A70(g_00000001417215E0), g_0000000141F6F218)
    {
        pVtbl = g_0000000141746120;
    }
    ~ClickCatcherWidget_00000001406C24C0()
    {
        pVtbl = g_0000000141746120;
    }
};

// 0x00000001406C24C0
EnumType_00000001406C24C0* sub_00000001406C24C0()
{
    static ClickCatcherWidget_00000001406C24C0 s_tType;
    return &s_tType;
}
