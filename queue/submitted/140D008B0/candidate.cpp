// The MiniMenuToggleWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D008B0
{
    EnumType_0000000140D008B0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D008B0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171FA18[];   // 0x000000014171FA18
extern const char g_0000000141D36170[];   // 0x0000000141D36170
extern const char g_000000014179A518[];   // 0x000000014179A518

struct MiniMenuToggleWidget_0000000140D008B0 : EnumType_0000000140D008B0
{
    MiniMenuToggleWidget_0000000140D008B0() : EnumType_0000000140D008B0("MiniMenuToggleWidget", sub_0000000140665A70(g_000000014171FA18), g_0000000141D36170)
    {
        pVtbl = g_000000014179A518;
    }
    ~MiniMenuToggleWidget_0000000140D008B0()
    {
        pVtbl = g_000000014179A518;
    }
};

// 0x0000000140D008B0
EnumType_0000000140D008B0* sub_0000000140D008B0()
{
    static MiniMenuToggleWidget_0000000140D008B0 s_tType;
    return &s_tType;
}
