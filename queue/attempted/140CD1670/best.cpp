// The RunButtonWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CD1670
{
    EnumType_0000000140CD1670(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CD1670();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171FA18[];   // 0x000000014171FA18
extern const char g_0000000141D34C40[];   // 0x0000000141D34C40
extern const char g_0000000141797390[];   // 0x0000000141797390

struct RunButtonWidget_0000000140CD1670 : EnumType_0000000140CD1670
{
    RunButtonWidget_0000000140CD1670() : EnumType_0000000140CD1670("RunButtonWidget", sub_0000000140665A70(g_000000014171FA18), g_0000000141D34C40)
    {
        pVtbl = g_0000000141797390;
    }
    ~RunButtonWidget_0000000140CD1670()
    {
        pVtbl = g_0000000141797390;
    }
};

// 0x0000000140CD1670
EnumType_0000000140CD1670* sub_0000000140CD1670()
{
    static RunButtonWidget_0000000140CD1670 s_tType;
    return &s_tType;
}
