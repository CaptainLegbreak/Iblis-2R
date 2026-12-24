// The UISwitcherPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141634E38[];   // 0x0000000141634E38

struct UISwitcherPanel_00000001401ACE90 : EnumType_0000000140122310
{
    UISwitcherPanel_00000001401ACE90(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141634E38;
    }
    ~UISwitcherPanel_00000001401ACE90()
    {
        pVtbl = g_0000000141634E38;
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
// 0x00000001401ACE90
EnumType_0000000140122310* sub_00000001401ACE90()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("UI"))), { 4, 8, 0x188 } },
        { "interruptablePanels", 5, 0x18C, (const void*)((long long)sub_00000001405F6130((const char*)("UI"))), { 4, 8, 0x1AC } },
        { "rememberLastPanel", 1, 0x1B4, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static UISwitcherPanel_00000001401ACE90 s_tType("UISwitcherPanel", ((long long)sub_00000001405F6130((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
