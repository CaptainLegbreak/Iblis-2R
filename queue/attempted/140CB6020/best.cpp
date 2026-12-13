// The EndScreenPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CB6020
{
    EnumType_0000000140CB6020(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CB6020();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F70F28[];   // 0x0000000141F70F28
extern const char g_0000000141794A88[];   // 0x0000000141794A88

struct EndScreenPanel_0000000140CB6020 : EnumType_0000000140CB6020
{
    EndScreenPanel_0000000140CB6020() : EnumType_0000000140CB6020("EndScreenPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F70F28)
    {
        pVtbl = g_0000000141794A88;
    }
    ~EndScreenPanel_0000000140CB6020()
    {
        pVtbl = g_0000000141794A88;
    }
};

// 0x0000000140CB6020
EnumType_0000000140CB6020* sub_0000000140CB6020()
{
    static EndScreenPanel_0000000140CB6020 s_tType;
    return &s_tType;
}
