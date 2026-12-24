// The MainMenuHDPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141649898[];   // 0x0000000141649898

struct MainMenuHDPanel_0000000140481AF0 : EnumType_0000000140122310
{
    MainMenuHDPanel_0000000140481AF0(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141649898;
    }
    ~MainMenuHDPanel_0000000140481AF0()
    {
        pVtbl = g_0000000141649898;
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
// 0x0000000140481AF0
EnumType_0000000140122310* sub_0000000140481AF0()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("PlayerClassScale"))), { 8, 8, 0x1C8 } },
        { "onlinePlayButtonPosition", 4, 0x28C, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "offlinePlayButtonPosition", 4, 0x294, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "shiftStatusIconPosition1", 4, 0x29C, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "shiftStatusIconPosition2", 4, 0x2A4, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "deadHardcoreTint", 4, 0x2C4, (const void*)((long long)sub_00000001405F6130((const char*)("Color"))), { 0x10, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static MainMenuHDPanel_0000000140481AF0 s_tType("MainMenuHDPanel", ((long long)sub_00000001405F6130((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
