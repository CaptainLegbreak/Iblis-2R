// The ListWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014173FB70[];   // 0x000000014173FB70

struct ListWidget_000000014067EB70 : EnumType_000000014014D5A0
{
    ListWidget_000000014067EB70(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014173FB70;
    }
    ~ListWidget_000000014067EB70()
    {
        pVtbl = g_000000014173FB70;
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
// 0x000000014067EB70
EnumType_000000014014D5A0* sub_000000014067EB70()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("ListDirection"))), { 4, -1, -1 } },
        { "selectorName", 3, 0x118, nullptr, { 0x28, -1, -1 } },
        { "itemSelectionMessage", 6, 0xE0, nullptr, { 0x20, -1, -1 } },
        { "isHoverList", 1, 0x100, nullptr, { 1, -1, -1 } },
        { "selectionChangedSound", 3, 0x150, nullptr, { 0x28, -1, -1 } },
        { "selectItemsOnControllerFocus", 1, 0x101, nullptr, { 1, -1, -1 } },
        { "selectInactiveItems", 1, 0x102, nullptr, { 1, -1, -1 } },
        { "alternativeY", 0, 0x10C, nullptr, { 4, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static ListWidget_000000014067EB70 s_tType("ListWidget", ((long long)sub_0000000140665A70((const char*)("ScrollViewWidget"))), s_aProperties);
    return &s_tType;
}
