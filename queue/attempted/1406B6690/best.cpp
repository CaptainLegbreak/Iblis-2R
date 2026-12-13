// The RepeatButtonWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406B6690
{
    EnumType_00000001406B6690(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406B6690();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171FA18[];   // 0x000000014171FA18
extern const char g_0000000141D31650[];   // 0x0000000141D31650
extern const char g_0000000141744E20[];   // 0x0000000141744E20

struct RepeatButtonWidget_00000001406B6690 : EnumType_00000001406B6690
{
    RepeatButtonWidget_00000001406B6690() : EnumType_00000001406B6690("RepeatButtonWidget", sub_0000000140665A70(g_000000014171FA18), g_0000000141D31650)
    {
        pVtbl = g_0000000141744E20;
    }
    ~RepeatButtonWidget_00000001406B6690()
    {
        pVtbl = g_0000000141744E20;
    }
};

// 0x00000001406B6690
EnumType_00000001406B6690* sub_00000001406B6690()
{
    static RepeatButtonWidget_00000001406B6690 s_tType;
    return &s_tType;
}
