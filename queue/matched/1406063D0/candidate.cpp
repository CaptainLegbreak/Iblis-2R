// The TextBoxWidget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetType
{
    WidgetType(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141652698[];   // 0x0000000141652698

struct TextBoxWidget_00000001406063D0 : WidgetType
{
    TextBoxWidget_00000001406063D0(const char* szName, long long nBase, const void* pProperties) : WidgetType(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141652698;
    }
    ~TextBoxWidget_00000001406063D0()
    {
        pVtbl = g_0000000141652698;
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
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A property's kind (int 0, bool 1, float 2, string 3). In the original this is a per-type function of another file that
// the link inlined, after the compiler had moved the constant part of the table to static data: everything from here on
// is stored at run time. non-original: the test on the next name's address stands for that call and leaves no code.
__forceinline int RuntimeKind(int nKind, const char* szNext)
{
    if ((unsigned long long)szNext & 3)
        _ReadWriteBarrier();
    return nKind;
}

// The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.
// 0x00000001406063D0
WidgetType* sub_00000001406063D0()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, RuntimeKind(3, "fontType"), 0x88, nullptr, { 0x28, -1, -1 } },
        { "fontType", 5, 0xB0, (const void*)((long long)sub_00000001405F6130((const char*)("EFONTTYPE"))), { 4, -1, -1 } },
        { "style", 4, 0xB4, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontStyle"))), { 0xA0, -1, -1 } },
        { "altStyle", 4, 0x154, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontStyle"))), { 0xA0, -1, -1 } },
        { "fitToText", 1, 0x1F4, nullptr, { 1, -1, -1 } },
        { "useAltStyleIfDoesntFit", 1, 0x1F5, nullptr, { 1, -1, -1 } },
        { "truncateWithEllipsis", 1, 0x1F6, nullptr, { 1, -1, -1 } },
        { "keepLastLetter", 1, 0x1F8, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static TextBoxWidget_00000001406063D0 s_tType("TextBoxWidget", ((long long)sub_00000001405F6130((const char*)("Widget"))), s_aProperties);
    return &s_tType;
}
