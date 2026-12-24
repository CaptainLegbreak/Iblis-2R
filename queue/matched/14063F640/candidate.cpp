// The RecyclingListWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141657C38[];   // 0x0000000141657C38

struct RecyclingListWidget_000000014063F640 : EnumType_0000000140122310
{
    RecyclingListWidget_000000014063F640(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141657C38;
    }
    ~RecyclingListWidget_000000014063F640()
    {
        pVtbl = g_0000000141657C38;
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
// 0x000000014063F640
EnumType_0000000140122310* sub_000000014063F640()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, RuntimeKind(2, "direction"), 0x174, nullptr, { 4, -1, -1 } },
        { "direction", 5, 0xE0, (const void*)((long long)sub_00000001405F6130((const char*)("ListDirection"))), { 4, -1, -1 } },
        { "offsetListOnNewItemAtEnd", 1, 0x1C8, nullptr, { 1, -1, -1 } },
        { "selectorName", 3, 0xF0, nullptr, { 0x28, -1, -1 } },
        { "itemSelectionMessage", 6, 0x120, nullptr, { 0x20, -1, -1 } },
        { "isHoverList", 1, 0x16A, nullptr, { 1, -1, -1 } },
        { "hasNestedFocusableWidgets", 1, 0x168, nullptr, { 1, -1, -1 } },
        { "navigationWrapsList", 1, 0x169, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static RecyclingListWidget_000000014063F640 s_tType("RecyclingListWidget", ((long long)sub_00000001405F6130((const char*)("ScrollViewWidget"))), s_aProperties);
    return &s_tType;
}
