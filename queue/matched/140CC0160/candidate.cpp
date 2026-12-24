// The CharacterCreatePanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416B1828[];   // 0x00000001416B1828

struct CharacterCreatePanel_0000000140CC0160 : EnumType_0000000140122310
{
    CharacterCreatePanel_0000000140CC0160(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416B1828;
    }
    ~CharacterCreatePanel_0000000140CC0160()
    {
        pVtbl = g_00000001416B1828;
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
// 0x0000000140CC0160
EnumType_0000000140122310* sub_0000000140CC0160()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "barbarianNames", 3, 0x210, nullptr, { 0x28, 0x1E, 0x6C0 } },
        { "amazonNames", 3, 0x6C8, nullptr, { 0x28, 0x1E, 0xB78 } },
        { "sorceressNames", 3, 0xB80, nullptr, { 0x28, 0x1E, 0x1030 } },
        { "paladinNames", 3, 0x1038, nullptr, { 0x28, 0x1E, 0x14E8 } },
        { "necromancerNames", 3, 0x14F0, nullptr, { 0x28, 0x1E, 0x19A0 } },
        { "assassinNames", 3, 0x19A8, nullptr, { 0x28, 0x1E, 0x1E58 } },
        { "druidNames", 3, 0x1E60, nullptr, { 0x28, 0x1E, 0x2310 } },
        { "warlockNames", 3, 0x2318, nullptr, { 0x28, 0x1E, 0x27C8 } },
        { "gameVersionNames", 3, 0x27D0, nullptr, { 0x28, 4, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static CharacterCreatePanel_0000000140CC0160 s_tType("CharacterCreatePanel", ((long long)sub_00000001405F6130((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
