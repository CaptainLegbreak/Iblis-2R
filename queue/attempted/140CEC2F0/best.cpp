// The LootFilterBaseModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CEC2F0
{
    EnumType_0000000140CEC2F0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CEC2F0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F71228[];   // 0x0000000141F71228
extern const char g_0000000141799020[];   // 0x0000000141799020

struct LootFilterBaseModal_0000000140CEC2F0 : EnumType_0000000140CEC2F0
{
    LootFilterBaseModal_0000000140CEC2F0() : EnumType_0000000140CEC2F0("LootFilterBaseModal", sub_0000000140665A70(g_000000014171E3B4), g_0000000141F71228)
    {
        pVtbl = g_0000000141799020;
    }
    ~LootFilterBaseModal_0000000140CEC2F0()
    {
        pVtbl = g_0000000141799020;
    }
};

// 0x0000000140CEC2F0
EnumType_0000000140CEC2F0* sub_0000000140CEC2F0()
{
    static LootFilterBaseModal_0000000140CEC2F0 s_tType;
    return &s_tType;
}
