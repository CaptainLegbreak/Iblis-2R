// The MiniMenuQuestAlertButtonWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC6060
{
    EnumType_0000000140CC6060(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC6060();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141795770[];   // 0x0000000141795770
extern const char g_0000000141D345B0[];   // 0x0000000141D345B0
extern const char g_00000001417966E8[];   // 0x00000001417966E8

struct MiniMenuQuestAlertButtonWidget_0000000140CC6060 : EnumType_0000000140CC6060
{
    MiniMenuQuestAlertButtonWidget_0000000140CC6060() : EnumType_0000000140CC6060("MiniMenuQuestAlertButtonWidget", sub_0000000140665A70(g_0000000141795770), g_0000000141D345B0)
    {
        pVtbl = g_00000001417966E8;
    }
    ~MiniMenuQuestAlertButtonWidget_0000000140CC6060()
    {
        pVtbl = g_00000001417966E8;
    }
};

// 0x0000000140CC6060
EnumType_0000000140CC6060* sub_0000000140CC6060()
{
    static MiniMenuQuestAlertButtonWidget_0000000140CC6060 s_tType;
    return &s_tType;
}
