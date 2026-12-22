// The InputTextBoxWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
long long sub_0000000140665A70(const void* pName);   // 0x0000000140665A70
extern char g_0000000141740010[];   // 0x0000000141740010

struct InputTextBoxWidget_0000000140681A50 : EnumType_000000014014D5A0
{
    InputTextBoxWidget_0000000140681A50(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141740010;
    }
    ~InputTextBoxWidget_0000000140681A50()
    {
        pVtbl = g_0000000141740010;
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
// 0x0000000140681A50
EnumType_000000014014D5A0* sub_0000000140681A50()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)sub_0000000140665A70("EFONTTYPE"), { 4, -1, -1 } },
        { "fontStyle", 4, 0x658, (const void*)sub_0000000140665A70("D2WinFontStyle"), { 0xA0, -1, -1 } },
        { "backgroundColor", 4, 0x71C, (const void*)sub_0000000140665A70("Color"), { 0x10, -1, -1 } },
        { "cursorColor", 4, 0x72C, (const void*)sub_0000000140665A70("Color"), { 0x10, -1, -1 } },
        { "padding", 4, 0x73C, (const void*)sub_0000000140665A70("IntRectMargin"), { 0x10, -1, -1 } },
        { "canInsertNewlines", 1, 0x784, nullptr, { 1, -1, -1 } },
        { "alwaysAcceptsKeyInput", 1, 0x588, nullptr, { 1, -1, -1 } },
        { "virtualKeyboardType", 5, 0x58C, (const void*)sub_0000000140665A70("OsVirtualKeyboard::Type"), { 4, -1, -1 } },
        { "maxStringLength", 0, 0x780, nullptr, { 4, -1, -1 } },
        { "hint", 4, 0x788, (const void*)sub_0000000140665A70("TextBoxWidget"), { 0x230, -1, -1 } },
        { "onUpdateMessage", 6, 0x9B8, nullptr, { 0x20, -1, -1 } },
        { "imeEnabled", 1, 0xA20, nullptr, { 1, -1, -1 } },
        { "disabledFontColor", 4, 0x6FC, (const void*)sub_0000000140665A70("D2WinFontColor"), { 0x10, -1, -1 } },
        { "onReturnInputMessage", 6, 0x9D8, nullptr, { 0x20, -1, -1 } },
        { "leftCursorPadding", 0, 0x754, nullptr, { 4, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static InputTextBoxWidget_0000000140681A50 s_tType("InputTextBoxWidget", sub_0000000140665A70("FocusableWidget"), s_aProperties);
    return &s_tType;
}
