// The QuestLogPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CB6A90
{
    EnumType_0000000140CB6A90(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CB6A90();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141D33AD0[];   // 0x0000000141D33AD0
extern const char g_0000000141794D78[];   // 0x0000000141794D78

struct QuestLogPanel_0000000140CB6A90 : EnumType_0000000140CB6A90
{
    QuestLogPanel_0000000140CB6A90() : EnumType_0000000140CB6A90("QuestLogPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141D33AD0)
    {
        pVtbl = g_0000000141794D78;
    }
    ~QuestLogPanel_0000000140CB6A90()
    {
        pVtbl = g_0000000141794D78;
    }
};

// 0x0000000140CB6A90
EnumType_0000000140CB6A90* sub_0000000140CB6A90()
{
    static QuestLogPanel_0000000140CB6A90 s_tType;
    return &s_tType;
}
