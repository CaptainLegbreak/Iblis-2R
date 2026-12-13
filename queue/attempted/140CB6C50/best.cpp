// The QuestLogSpeechPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CB6C50
{
    EnumType_0000000140CB6C50(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CB6C50();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F70F58[];   // 0x0000000141F70F58
extern const char g_0000000141794C40[];   // 0x0000000141794C40

struct QuestLogSpeechPanel_0000000140CB6C50 : EnumType_0000000140CB6C50
{
    QuestLogSpeechPanel_0000000140CB6C50() : EnumType_0000000140CB6C50("QuestLogSpeechPanel", sub_0000000140665A70(g_000000014171E3B4), g_0000000141F70F58)
    {
        pVtbl = g_0000000141794C40;
    }
    ~QuestLogSpeechPanel_0000000140CB6C50()
    {
        pVtbl = g_0000000141794C40;
    }
};

// 0x0000000140CB6C50
EnumType_0000000140CB6C50* sub_0000000140CB6C50()
{
    static QuestLogSpeechPanel_0000000140CB6C50 s_tType;
    return &s_tType;
}
