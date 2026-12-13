// The AnimatedImageWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014067BD20
{
    EnumType_000000014067BD20(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014067BD20();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173E3A0[];   // 0x000000014173E3A0
extern const char g_0000000141D2E800[];   // 0x0000000141D2E800
extern const char g_000000014173F7D8[];   // 0x000000014173F7D8

struct AnimatedImageWidget_000000014067BD20 : EnumType_000000014067BD20
{
    AnimatedImageWidget_000000014067BD20() : EnumType_000000014067BD20("AnimatedImageWidget", sub_0000000140665A70(g_000000014173E3A0), g_0000000141D2E800)
    {
        pVtbl = g_000000014173F7D8;
    }
    ~AnimatedImageWidget_000000014067BD20()
    {
        pVtbl = g_000000014173F7D8;
    }
};

// 0x000000014067BD20
EnumType_000000014067BD20* sub_000000014067BD20()
{
    static AnimatedImageWidget_000000014067BD20 s_tType;
    return &s_tType;
}
