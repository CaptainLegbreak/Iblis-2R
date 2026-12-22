// The LoadScreenPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D27F60[];   // 0x0000000141D27F60
extern const char g_000000014171E2C0[];   // 0x000000014171E2C0

struct LoadScreenPanel_000000014018B780 : EnumType_000000014014D5A0
{
    LoadScreenPanel_000000014018B780() : EnumType_000000014014D5A0("LoadScreenPanel", ((long long)sub_0000000140665A70((const char*)g_000000014171DF28)), g_0000000141D27F60)
    {
        pVtbl = g_000000014171E2C0;
    }
    ~LoadScreenPanel_000000014018B780()
    {
        pVtbl = g_000000014171E2C0;
    }
};

// 0x000000014018B780
EnumType_000000014014D5A0* sub_000000014018B780()
{
    static LoadScreenPanel_000000014018B780 s_tType;
    return &s_tType;
}
