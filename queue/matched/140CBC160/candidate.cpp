// The CharacterCreateStateAnimations UI type: built on first use from its name, its base type and its table of properties.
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
// 0x0000000140CBC160
void sub_0000000140CBC160()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("CharacterCreateAnimation"))), { 0x58, -1, -1 } },
        { "onHover", 4, 0x58, (const void*)((long long)sub_00000001405F6130((const char*)("CharacterCreateAnimation"))), { 0x58, -1, -1 } },
        { "onSelect", 4, 0xB0, (const void*)((long long)sub_00000001405F6130((const char*)("CharacterCreateAnimation"))), { 0x58, -1, -1 } },
        { "selected", 4, 0x108, (const void*)((long long)sub_00000001405F6130((const char*)("CharacterCreateAnimation"))), { 0x58, -1, -1 } },
        { "onUnselect", 4, 0x160, (const void*)((long long)sub_00000001405F6130((const char*)("CharacterCreateAnimation"))), { 0x58, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static EnumType_0000000140122310 s_tType("CharacterCreateStateAnimations", 0, s_aProperties);
}
