// The CharacterStatsPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416AA710[];   // 0x00000001416AA710

struct CharacterStatsPanel_0000000140C57B20 : EnumType_0000000140122310
{
    CharacterStatsPanel_0000000140C57B20(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416AA710;
    }
    ~CharacterStatsPanel_0000000140C57B20()
    {
        pVtbl = g_00000001416AA710;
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
// 0x0000000140C57B20
EnumType_0000000140122310* sub_0000000140C57B20()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "statPointsRemainingActiveFontColor", 4, 0x178, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "statPointsRemainingInactiveFontColor", 4, 0x188, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static CharacterStatsPanel_0000000140C57B20 s_tType("CharacterStatsPanel", ((long long)sub_00000001405F6130((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
