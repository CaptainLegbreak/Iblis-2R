// The ChronicleRunewordsListPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D12F80
{
    EnumType_0000000140D12F80(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D12F80();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794DB0[];   // 0x0000000141794DB0
extern const char g_0000000141F714F8[];   // 0x0000000141F714F8
extern const char g_000000014179C5A8[];   // 0x000000014179C5A8

struct ChronicleRunewordsListPanel_0000000140D12F80 : EnumType_0000000140D12F80
{
    ChronicleRunewordsListPanel_0000000140D12F80() : EnumType_0000000140D12F80("ChronicleRunewordsListPanel", sub_0000000140665A70(g_0000000141794DB0), g_0000000141F714F8)
    {
        pVtbl = g_000000014179C5A8;
    }
    ~ChronicleRunewordsListPanel_0000000140D12F80()
    {
        pVtbl = g_000000014179C5A8;
    }
};

// 0x0000000140D12F80
EnumType_0000000140D12F80* sub_0000000140D12F80()
{
    static ChronicleRunewordsListPanel_0000000140D12F80 s_tType;
    return &s_tType;
}
