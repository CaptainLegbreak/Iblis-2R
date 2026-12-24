// The InventorySlotWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141635E38[];   // 0x0000000141635E38

struct InventorySlotWidget_00000001401D9700 : EnumType_0000000140122310
{
    InventorySlotWidget_00000001401D9700(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141635E38;
    }
    ~InventorySlotWidget_00000001401D9700()
    {
        pVtbl = g_0000000141635E38;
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
// 0x00000001401D9700
EnumType_0000000140122310* sub_00000001401D9700()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("EINVBODYLOC"))), { 4, -1, -1 } },
        { "swappedOffset", 4, 0x5DC, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "itemOffset", 4, 0x5E4, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "backgroundOffset", 4, 0x5EC, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "backgroundFilename", 3, 0x5F8, nullptr, { 0x28, -1, -1 } },
        { "backgroundFrame", 0, 0x620, nullptr, { 4, -1, -1 } },
        { "backgroundScale", 2, 0x5F4, nullptr, { 4, -1, -1 } },
        { "isHireable", 1, 0x638, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static InventorySlotWidget_00000001401D9700 s_tType("InventorySlotWidget", ((long long)sub_00000001405F6130((const char*)("InventoryItemWidget"))), s_aProperties);
    return &s_tType;
}
