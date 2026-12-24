// The PartyPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416A68E8[];   // 0x00000001416A68E8

struct PartyPanel_0000000140C2E840 : EnumType_0000000140122310
{
    PartyPanel_0000000140C2E840(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416A68E8;
    }
    ~PartyPanel_0000000140C2E840()
    {
        pVtbl = g_00000001416A68E8;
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
// 0x0000000140C2E840
EnumType_0000000140122310* sub_0000000140C2E840()
{
    static Property_1401AE120 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "playerOffset", 4, 0x170, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "squelchOffset", 4, 0x178, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "generalOffset", 4, 0x180, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "partyBarOffset", 4, 0x188, (const void*)((long long)sub_00000001405F6130((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "hostileColor", 4, 0x218, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "yourPartyColor", 4, 0x228, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "inAnotherPartyColor", 4, 0x238, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "unpartiedColor", 4, 0x248, (const void*)((long long)sub_00000001405F6130((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "nonHardcoreSquelchXPosition", 0, 0x258, nullptr, { 4, -1, -1 } },
        { "hardcoreSquelchXPosition", 0, 0x25C, nullptr, { 4, -1, -1 } },
        { "partyFrameFilename", 3, 0x1C0, nullptr, { 0x28, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static PartyPanel_0000000140C2E840 s_tType("PartyPanel", ((long long)sub_00000001405F6130((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
