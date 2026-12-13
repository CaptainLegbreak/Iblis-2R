// The ButtonBindingModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D13130
{
    EnumType_0000000140D13130(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D13130();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F71528[];   // 0x0000000141F71528
extern const char g_000000014179C5F0[];   // 0x000000014179C5F0

struct ButtonBindingModal_0000000140D13130 : EnumType_0000000140D13130
{
    ButtonBindingModal_0000000140D13130() : EnumType_0000000140D13130("ButtonBindingModal", sub_0000000140665A70(g_000000014171E3B4), g_0000000141F71528)
    {
        pVtbl = g_000000014179C5F0;
    }
    ~ButtonBindingModal_0000000140D13130()
    {
        pVtbl = g_000000014179C5F0;
    }
};

// 0x0000000140D13130
EnumType_0000000140D13130* sub_0000000140D13130()
{
    static ButtonBindingModal_0000000140D13130 s_tType;
    return &s_tType;
}
