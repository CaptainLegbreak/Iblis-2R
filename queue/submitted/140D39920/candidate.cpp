// The LobbyChatPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D39920
{
    EnumType_0000000140D39920(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D39920();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F71648[];   // 0x0000000141F71648
extern const char g_000000014179E188[];   // 0x000000014179E188

struct LobbyChatPanel_0000000140D39920 : EnumType_0000000140D39920
{
    LobbyChatPanel_0000000140D39920() : EnumType_0000000140D39920("LobbyChatPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F71648)
    {
        pVtbl = g_000000014179E188;
    }
    ~LobbyChatPanel_0000000140D39920()
    {
        pVtbl = g_000000014179E188;
    }
};

// 0x0000000140D39920
EnumType_0000000140D39920* sub_0000000140D39920()
{
    static LobbyChatPanel_0000000140D39920 s_tType;
    return &s_tType;
}
