// The ExpBarWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CBC290
{
    EnumType_0000000140CBC290(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CBC290();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141721458[];   // 0x0000000141721458
extern const char g_0000000141D33FB0[];   // 0x0000000141D33FB0
extern const char g_0000000141795420[];   // 0x0000000141795420

struct ExpBarWidget_0000000140CBC290 : EnumType_0000000140CBC290
{
    ExpBarWidget_0000000140CBC290() : EnumType_0000000140CBC290("ExpBarWidget", sub_0000000140665A70(g_0000000141721458), g_0000000141D33FB0)
    {
        pVtbl = g_0000000141795420;
    }
    ~ExpBarWidget_0000000140CBC290()
    {
        pVtbl = g_0000000141795420;
    }
};

// 0x0000000140CBC290
EnumType_0000000140CBC290* sub_0000000140CBC290()
{
    static ExpBarWidget_0000000140CBC290 s_tType;
    return &s_tType;
}
