// The ImageWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014066BE80
{
    EnumType_000000014066BE80(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014066BE80();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173E7B0[];   // 0x000000014173E7B0
extern const char g_0000000141D2D660[];   // 0x0000000141D2D660
extern const char g_000000014173E858[];   // 0x000000014173E858

struct ImageWidget_000000014066BE80 : EnumType_000000014066BE80
{
    ImageWidget_000000014066BE80() : EnumType_000000014066BE80("ImageWidget", sub_0000000140665A70(g_000000014173E7B0), g_0000000141D2D660)
    {
        pVtbl = g_000000014173E858;
    }
    ~ImageWidget_000000014066BE80()
    {
        pVtbl = g_000000014173E858;
    }
};

// 0x000000014066BE80
EnumType_000000014066BE80* sub_000000014066BE80()
{
    static ImageWidget_000000014066BE80 s_tType;
    return &s_tType;
}
