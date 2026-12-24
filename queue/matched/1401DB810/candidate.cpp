// The InventoryGridWidget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetType
{
    WidgetType(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141636250[];   // 0x0000000141636250

struct InventoryGridWidget_00000001401DB810 : WidgetType
{
    InventoryGridWidget_00000001401DB810(const char* szName, long long nBase, const void* pProperties) : WidgetType(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141636250;
    }
    ~InventoryGridWidget_00000001401DB810()
    {
        pVtbl = g_0000000141636250;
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
// 0x00000001401DB810
WidgetType* sub_00000001401DB810()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "directionBufferMilliseconds", 0, 0x618, nullptr, { 4, -1, -1 } },
        { "angleWeight", 2, 0x61C, nullptr, { 4, -1, -1 } },
        { "distanceWeight", 2, 0x620, nullptr, { 4, -1, -1 } },
        { "useExponentialWeights", 1, 0x624, nullptr, { 1, -1, -1 } },
        { "useExactAngleFocusing", 1, 0x625, nullptr, { 1, -1, -1 } },
        { "focusCenterOfItems", 1, 0x626, nullptr, { 1, -1, -1 } },
        { "chronicleFlourishOffset", 4, 0x634, (const void*)((long long)sub_00000001405F6130((const char*)("bcVec2"))), { 8, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static InventoryGridWidget_00000001401DB810 s_tType("InventoryGridWidget", ((long long)sub_00000001405F6130((const char*)("InventoryItemWidget"))), s_aProperties);
    return &s_tType;
}
