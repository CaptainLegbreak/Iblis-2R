// The ChatChannelsWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406C8AD0
{
    EnumType_00000001406C8AD0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406C8AD0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171CB40[];   // 0x000000014171CB40
extern const char g_0000000141F6F278[];   // 0x0000000141F6F278
extern const char g_0000000141746BF0[];   // 0x0000000141746BF0

struct ChatChannelsWidget_00000001406C8AD0 : EnumType_00000001406C8AD0
{
    ChatChannelsWidget_00000001406C8AD0() : EnumType_00000001406C8AD0("ChatChannelsWidget", sub_0000000140665A70(g_000000014171CB40), g_0000000141F6F278)
    {
        pVtbl = g_0000000141746BF0;
    }
    ~ChatChannelsWidget_00000001406C8AD0()
    {
        pVtbl = g_0000000141746BF0;
    }
};

// 0x00000001406C8AD0
EnumType_00000001406C8AD0* sub_00000001406C8AD0()
{
    static ChatChannelsWidget_00000001406C8AD0 s_tType;
    return &s_tType;
}
