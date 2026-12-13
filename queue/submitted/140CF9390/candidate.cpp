// The ScrollingSpeechWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CF9390
{
    EnumType_0000000140CF9390(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CF9390();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173FAA0[];   // 0x000000014173FAA0
extern const char g_0000000141D35C90[];   // 0x0000000141D35C90
extern const char g_0000000141799AC8[];   // 0x0000000141799AC8

struct ScrollingSpeechWidget_0000000140CF9390 : EnumType_0000000140CF9390
{
    ScrollingSpeechWidget_0000000140CF9390() : EnumType_0000000140CF9390("ScrollingSpeechWidget", sub_0000000140665A70(g_000000014173FAA0), g_0000000141D35C90)
    {
        pVtbl = g_0000000141799AC8;
    }
    ~ScrollingSpeechWidget_0000000140CF9390()
    {
        pVtbl = g_0000000141799AC8;
    }
};

// 0x0000000140CF9390
EnumType_0000000140CF9390* sub_0000000140CF9390()
{
    static ScrollingSpeechWidget_0000000140CF9390 s_tType;
    return &s_tType;
}
