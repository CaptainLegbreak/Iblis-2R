// The LevelUpButtonWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416AA970[];   // 0x00000001416AA970

struct LevelUpButtonWidget_0000000140C5D050 : EnumType_0000000140122310
{
    LevelUpButtonWidget_0000000140C5D050(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416AA970;
    }
    ~LevelUpButtonWidget_0000000140C5D050()
    {
        pVtbl = g_00000001416AA970;
    }
};

// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401AE120
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401AE120
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401AE120 tSize;           // 0x20
};

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x0000000140C5D050
EnumType_0000000140122310* sub_0000000140C5D050()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("LevelUpType"))), { 4, 3, 0xA94 } },
        { "isFloating", 1, 0xA98, nullptr, { 1, -1, -1 } },
        { "leftPanelOffset", 4, 0xA9C, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "leftPanel800BonusOffset", 4, 0xAA4, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "rightPanelOffset", 4, 0xAAC, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "rightPanel800BonusOffset", 4, 0xAB4, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "socketFilename", 3, 0xAC0, nullptr, { 0x28, -1, -1 } },
        { "socketOffset", 4, 0xAE8, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "labels", 3, 0xAF0, nullptr, { 0x28, 8, -1 } },
        { "tooltipOffset", 4, 0xC30, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "newStatsButtonOverlapOffset", 4, 0xC38, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static LevelUpButtonWidget_0000000140C5D050 s_tType("LevelUpButtonWidget", ((long long)sub_00000001405F6130((const char*)("ButtonWidget"))), s_aProperties);
    return &s_tType;
}
