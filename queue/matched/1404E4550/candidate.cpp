// The TutorialTooltip UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141737430[];   // 0x0000000141737430

struct TutorialTooltip_00000001404E4550 : EnumType_000000014014D5A0
{
    TutorialTooltip_00000001404E4550(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141737430;
    }
    ~TutorialTooltip_00000001404E4550()
    {
        pVtbl = g_0000000141737430;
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
// 0x00000001404E4550
EnumType_000000014014D5A0* sub_00000001404E4550()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("TutorialTooltipChildFormat"))), { 0xB8, 0xA, 0x1A0 } },
        { "childFormatLobby", 4, 0x8E8, (const void*)((long long)sub_0000000140665A70((const char*)("TutorialTooltipChildFormat"))), { 0xB8, 0xA, 0x1A4 } },
        { "childFormatFinder", 4, 0x1018, (const void*)((long long)sub_0000000140665A70((const char*)("TutorialTooltipChildFormat"))), { 0xB8, 0xA, 0x1A8 } },
        { "childFormatMode", 4, 0x1748, (const void*)((long long)sub_0000000140665A70((const char*)("TutorialTooltipChildFormat"))), { 0xB8, 0xA, 0x1AC } },
        { "childFormatConsoleMainMenu", 4, 0x1E78, (const void*)((long long)sub_0000000140665A70((const char*)("TutorialTooltipChildFormat"))), { 0xB8, 0xA, 0x1B0 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static TutorialTooltip_00000001404E4550 s_tType("TutorialTooltip", ((long long)sub_0000000140665A70((const char*)("Modal"))), s_aProperties);
    return &s_tType;
}
