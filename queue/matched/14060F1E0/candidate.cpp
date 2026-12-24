// The ListWidget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetType
{
    WidgetType(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141652EE8[];   // 0x0000000141652EE8

struct ListWidget_000000014060F1E0 : WidgetType
{
    ListWidget_000000014060F1E0(const char* szName, long long nBase, const void* pProperties) : WidgetType(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141652EE8;
    }
    ~ListWidget_000000014060F1E0()
    {
        pVtbl = g_0000000141652EE8;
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
// 0x000000014060F1E0
WidgetType* sub_000000014060F1E0()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("ListDirection"))), { 4, -1, -1 } },
        { "selectorName", 3, 0x118, nullptr, { 0x28, -1, -1 } },
        { "itemSelectionMessage", 6, 0xE0, nullptr, { 0x20, -1, -1 } },
        { "isHoverList", 1, 0x100, nullptr, { 1, -1, -1 } },
        { "selectionChangedSound", 3, 0x150, nullptr, { 0x28, -1, -1 } },
        { "selectItemsOnControllerFocus", 1, 0x101, nullptr, { 1, -1, -1 } },
        { "selectInactiveItems", 1, 0x102, nullptr, { 1, -1, -1 } },
        { "alternativeY", 0, 0x10C, nullptr, { 4, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static ListWidget_000000014060F1E0 s_tType("ListWidget", ((long long)sub_00000001405F6130((const char*)("ScrollViewWidget"))), s_aProperties);
    return &s_tType;
}
