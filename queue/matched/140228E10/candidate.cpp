// The ChatPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F6C9F0[];   // 0x0000000141F6C9F0
extern const char g_0000000141722A00[];   // 0x0000000141722A00

struct ChatPanel_0000000140228E10 : EnumType_000000014014D5A0
{
    ChatPanel_0000000140228E10() : EnumType_000000014014D5A0("ChatPanel", ((long long)sub_0000000140665A70((const char*)g_000000014171DF28)), g_0000000141F6C9F0)
    {
        pVtbl = g_0000000141722A00;
    }
    ~ChatPanel_0000000140228E10()
    {
        pVtbl = g_0000000141722A00;
    }
};

// 0x0000000140228E10
EnumType_000000014014D5A0* sub_0000000140228E10()
{
    static ChatPanel_0000000140228E10 s_tType;
    return &s_tType;
}
