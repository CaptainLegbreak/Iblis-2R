// The CharacterCreatePanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014179EDB8[];   // 0x000000014179EDB8

struct CharacterCreatePanel_0000000140D43570 : EnumType_000000014014D5A0
{
    CharacterCreatePanel_0000000140D43570(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014179EDB8;
    }
    ~CharacterCreatePanel_0000000140D43570()
    {
        pVtbl = g_000000014179EDB8;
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
// 0x0000000140D43570
EnumType_000000014014D5A0* sub_0000000140D43570()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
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
    static CharacterCreatePanel_0000000140D43570 s_tType("CharacterCreatePanel", ((long long)sub_0000000140665A70((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
