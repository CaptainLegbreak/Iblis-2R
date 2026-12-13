// The MaskedInputTextBoxWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406CCE80
{
    EnumType_00000001406CCE80(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406CCE80();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173FC40[];   // 0x000000014173FC40
extern const char g_0000000141F6F2A8[];   // 0x0000000141F6F2A8
extern const char g_0000000141747040[];   // 0x0000000141747040

struct MaskedInputTextBoxWidget_00000001406CCE80 : EnumType_00000001406CCE80
{
    MaskedInputTextBoxWidget_00000001406CCE80() : EnumType_00000001406CCE80("MaskedInputTextBoxWidget", sub_0000000140665A70(g_000000014173FC40), g_0000000141F6F2A8)
    {
        pVtbl = g_0000000141747040;
    }
    ~MaskedInputTextBoxWidget_00000001406CCE80()
    {
        pVtbl = g_0000000141747040;
    }
};

// 0x00000001406CCE80
EnumType_00000001406CCE80* sub_00000001406CCE80()
{
    static MaskedInputTextBoxWidget_00000001406CCE80 s_tType;
    return &s_tType;
}
