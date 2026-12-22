// The InventoryGridWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_00000001417225C0[];   // 0x00000001417225C0

struct InventoryGridWidget_000000014021EF60 : EnumType_000000014014D5A0
{
    InventoryGridWidget_000000014021EF60(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_00000001417225C0;
    }
    ~InventoryGridWidget_000000014021EF60()
    {
        pVtbl = g_00000001417225C0;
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
// 0x000000014021EF60
EnumType_000000014014D5A0* sub_000000014021EF60()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "directionBufferMilliseconds", 0, 0x618, nullptr, { 4, -1, -1 } },
        { "angleWeight", 2, 0x61C, nullptr, { 4, -1, -1 } },
        { "distanceWeight", 2, 0x620, nullptr, { 4, -1, -1 } },
        { "useExponentialWeights", 1, 0x624, nullptr, { 1, -1, -1 } },
        { "useExactAngleFocusing", 1, 0x625, nullptr, { 1, -1, -1 } },
        { "focusCenterOfItems", 1, 0x626, nullptr, { 1, -1, -1 } },
        { "chronicleFlourishOffset", 4, 0x634, (const void*)((long long)sub_0000000140665A70((const char*)("bcVec2"))), { 8, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static InventoryGridWidget_000000014021EF60 s_tType("InventoryGridWidget", ((long long)sub_0000000140665A70((const char*)("InventoryItemWidget"))), s_aProperties);
    return &s_tType;
}
