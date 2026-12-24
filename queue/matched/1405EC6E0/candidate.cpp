// The FocusNavigation UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130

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
// 0x00000001405EC6E0
void sub_00000001405EC6E0()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("FocusLink"))), { 0x30, -1, -1 } },
        { "down", 4, 0x30, (const void*)((long long)sub_00000001405F6130((const char*)("FocusLink"))), { 0x30, -1, -1 } },
        { "left", 4, 0x60, (const void*)((long long)sub_00000001405F6130((const char*)("FocusLink"))), { 0x30, -1, -1 } },
        { "right", 4, 0x90, (const void*)((long long)sub_00000001405F6130((const char*)("FocusLink"))), { 0x30, -1, -1 } },
        { "next", 4, 0xC0, (const void*)((long long)sub_00000001405F6130((const char*)("FocusLink"))), { 0x30, -1, -1 } },
        { "previous", 4, 0xF0, (const void*)((long long)sub_00000001405F6130((const char*)("FocusLink"))), { 0x30, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static EnumType_0000000140122310 s_tType("FocusNavigation", 0, s_aProperties);
}
