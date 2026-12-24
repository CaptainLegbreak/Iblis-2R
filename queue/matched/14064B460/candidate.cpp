// The TableWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141658A98[];   // 0x0000000141658A98

struct TableWidget_000000014064B460 : EnumType_0000000140122310
{
    TableWidget_000000014064B460(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141658A98;
    }
    ~TableWidget_000000014064B460()
    {
        pVtbl = g_0000000141658A98;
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
// 0x000000014064B460
EnumType_0000000140122310* sub_000000014064B460()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("TableColumn"))), { 0xC, 4, 0xB8 } },
        { "rowHeight", 0, 0xBC, nullptr, { 4, -1, -1 } },
        { "cellPadding", 4, 0xC0, (const void*)((long long)sub_00000001405F6130((const char*)("IntRectMargin"))), { 0x10, -1, -1 } },
        { "generateFocusLinks", 1, 0xD0, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static TableWidget_000000014064B460 s_tType("TableWidget", ((long long)sub_00000001405F6130((const char*)("Widget"))), s_aProperties);
    return &s_tType;
}
