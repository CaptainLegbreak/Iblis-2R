// The Widget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetType
{
    WidgetType(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141651650[];   // 0x0000000141651650

struct Widget_00000001405F72B0 : WidgetType
{
    Widget_00000001405F72B0(const char* szName, long long nBase, const void* pProperties) : WidgetType(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141651650;
    }
    ~Widget_00000001405F72B0()
    {
        pVtbl = g_0000000141651650;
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
// 0x00000001405F72B0
WidgetType* sub_00000001405F72B0()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("ScaledIntRect"))), { 0x14, -1, -1 } },
        { "hitMargin", 4, 0x38, (const void*)((long long)sub_00000001405F6130((const char*)("IntRectMargin"))), { 0x10, -1, -1 } },
        { "anchor", 4, 0x48, (const void*)((long long)sub_00000001405F6130((const char*)("FloatPoint"))), { 8, -1, -1 } },
        { "fitToParent", 1, 0x52, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static Widget_00000001405F72B0 s_tType("Widget", ((long long)sub_00000001405F6130((const char*)(""))), s_aProperties);
    return &s_tType;
}
