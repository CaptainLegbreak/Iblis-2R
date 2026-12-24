// The ChatPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E7D770[];   // 0x0000000141E7D770
extern const char g_00000001416367B0[];   // 0x00000001416367B0

struct ChatPanel_00000001401E4E00 : EnumType_0000000140122310
{
    ChatPanel_00000001401E4E00() : EnumType_0000000140122310("ChatPanel", ((long long)sub_00000001405F6130("Panel")), g_0000000141E7D770)
    {
        pVtbl = g_00000001416367B0;
    }
    ~ChatPanel_00000001401E4E00()
    {
        pVtbl = g_00000001416367B0;
    }
};

// 0x00000001401E4E00
EnumType_0000000140122310* sub_00000001401E4E00()
{
    static ChatPanel_00000001401E4E00 s_tType;
    return &s_tType;
}
