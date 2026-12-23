// The PartyPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141793F20[];   // 0x0000000141793F20

struct PartyPanel_0000000140CAA4C0 : EnumType_000000014014D5A0
{
    PartyPanel_0000000140CAA4C0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141793F20;
    }
    ~PartyPanel_0000000140CAA4C0()
    {
        pVtbl = g_0000000141793F20;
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
// 0x0000000140CAA4C0
EnumType_000000014014D5A0* sub_0000000140CAA4C0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "playerOffset", 4, 0x170, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "squelchOffset", 4, 0x178, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "generalOffset", 4, 0x180, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "partyBarOffset", 4, 0x188, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "hostileColor", 4, 0x218, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "yourPartyColor", 4, 0x228, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "inAnotherPartyColor", 4, 0x238, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "unpartiedColor", 4, 0x248, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "nonHardcoreSquelchXPosition", 0, 0x258, nullptr, { 4, -1, -1 } },
        { "hardcoreSquelchXPosition", 0, 0x25C, nullptr, { 4, -1, -1 } },
        { "partyFrameFilename", 3, 0x1C0, nullptr, { 0x28, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static PartyPanel_0000000140CAA4C0 s_tType("PartyPanel", ((long long)sub_0000000140665A70((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
