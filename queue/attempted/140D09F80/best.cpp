// The MessageLogPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D09F80
{
    EnumType_0000000140D09F80(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D09F80();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x000000014171DF28
extern const char g_0000000141F71408[];   // 0x0000000141F71408
extern const char g_000000014179B4F8[];   // 0x000000014179B4F8

struct MessageLogPanel_0000000140D09F80 : EnumType_0000000140D09F80
{
    MessageLogPanel_0000000140D09F80() : EnumType_0000000140D09F80("MessageLogPanel", sub_0000000140665A70(g_000000014171DF28), g_0000000141F71408)
    {
        pVtbl = g_000000014179B4F8;
    }
    ~MessageLogPanel_0000000140D09F80()
    {
        pVtbl = g_000000014179B4F8;
    }
};

// 0x0000000140D09F80
EnumType_0000000140D09F80* sub_0000000140D09F80()
{
    static MessageLogPanel_0000000140D09F80 s_tType;
    return &s_tType;
}
