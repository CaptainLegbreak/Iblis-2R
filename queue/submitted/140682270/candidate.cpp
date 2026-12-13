// The TextInputModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140682270
{
    EnumType_0000000140682270(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140682270();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F6F128[];   // 0x0000000141F6F128
extern const char g_00000001417400C8[];   // 0x00000001417400C8

struct TextInputModal_0000000140682270 : EnumType_0000000140682270
{
    TextInputModal_0000000140682270() : EnumType_0000000140682270("TextInputModal", sub_0000000140665A70(g_000000014171E3B4), g_0000000141F6F128)
    {
        pVtbl = g_00000001417400C8;
    }
    ~TextInputModal_0000000140682270()
    {
        pVtbl = g_00000001417400C8;
    }
};

// 0x0000000140682270
EnumType_0000000140682270* sub_0000000140682270()
{
    static TextInputModal_0000000140682270 s_tType;
    return &s_tType;
}
