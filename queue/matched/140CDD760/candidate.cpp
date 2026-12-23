// The LevelUpButtonWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141797FE8[];   // 0x0000000141797FE8

struct LevelUpButtonWidget_0000000140CDD760 : EnumType_000000014014D5A0
{
    LevelUpButtonWidget_0000000140CDD760(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141797FE8;
    }
    ~LevelUpButtonWidget_0000000140CDD760()
    {
        pVtbl = g_0000000141797FE8;
    }
};

// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401F0850
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401F0850
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401F0850 tSize;           // 0x20
};

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x0000000140CDD760
EnumType_000000014014D5A0* sub_0000000140CDD760()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("LevelUpType"))), { 4, 3, 0xA94 } },
        { "isFloating", 1, 0xA98, nullptr, { 1, -1, -1 } },
        { "leftPanelOffset", 4, 0xA9C, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "leftPanel800BonusOffset", 4, 0xAA4, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "rightPanelOffset", 4, 0xAAC, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "rightPanel800BonusOffset", 4, 0xAB4, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "socketFilename", 3, 0xAC0, nullptr, { 0x28, -1, -1 } },
        { "socketOffset", 4, 0xAE8, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "labels", 3, 0xAF0, nullptr, { 0x28, 8, -1 } },
        { "tooltipOffset", 4, 0xC30, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "newStatsButtonOverlapOffset", 4, 0xC38, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static LevelUpButtonWidget_0000000140CDD760 s_tType("LevelUpButtonWidget", ((long long)sub_0000000140665A70((const char*)("ButtonWidget"))), s_aProperties);
    return &s_tType;
}
