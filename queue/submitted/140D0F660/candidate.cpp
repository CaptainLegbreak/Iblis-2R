// The ChronicleRecyclingListWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D0F660
{
    EnumType_0000000140D0F660(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D0F660();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173D208[];   // 0x000000014173D208
extern const char g_0000000141F714C8[];   // 0x0000000141F714C8
extern const char g_000000014179C1F0[];   // 0x000000014179C1F0

struct ChronicleRecyclingListWidget_0000000140D0F660 : EnumType_0000000140D0F660
{
    ChronicleRecyclingListWidget_0000000140D0F660() : EnumType_0000000140D0F660("ChronicleRecyclingListWidget", sub_0000000140665A70(g_000000014173D208), g_0000000141F714C8)
    {
        pVtbl = g_000000014179C1F0;
    }
    ~ChronicleRecyclingListWidget_0000000140D0F660()
    {
        pVtbl = g_000000014179C1F0;
    }
};

// 0x0000000140D0F660
EnumType_0000000140D0F660* sub_0000000140D0F660()
{
    static ChronicleRecyclingListWidget_0000000140D0F660 s_tType;
    return &s_tType;
}
