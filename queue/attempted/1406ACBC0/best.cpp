// The ClipViewWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406ACBC0
{
    EnumType_00000001406ACBC0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406ACBC0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171CB40[];   // 0x000000014171CB40
extern const char g_0000000141D30DE0[];   // 0x0000000141D30DE0
extern const char g_0000000141744650[];   // 0x0000000141744650

struct ClipViewWidget_00000001406ACBC0 : EnumType_00000001406ACBC0
{
    ClipViewWidget_00000001406ACBC0() : EnumType_00000001406ACBC0("ClipViewWidget", sub_0000000140665A70(g_000000014171CB40), g_0000000141D30DE0)
    {
        pVtbl = g_0000000141744650;
    }
    ~ClipViewWidget_00000001406ACBC0()
    {
        pVtbl = g_0000000141744650;
    }
};

// 0x00000001406ACBC0
EnumType_00000001406ACBC0* sub_00000001406ACBC0()
{
    static ClipViewWidget_00000001406ACBC0 s_tType;
    return &s_tType;
}
