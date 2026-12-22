// The HireablesPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014171EBB8[];   // 0x000000014171EBB8

struct HireablesPanel_00000001401A47B0 : EnumType_000000014014D5A0
{
    HireablesPanel_00000001401A47B0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014171EBB8;
    }
    ~HireablesPanel_00000001401A47B0()
    {
        pVtbl = g_000000014171EBB8;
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
// 0x00000001401A47B0
EnumType_000000014014D5A0* sub_00000001401A47B0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "secondSetPosition", 4, 0x178, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "summonsUseSecondSet", 1, 0x180, nullptr, { 1, -1, -1 } },
        { "nextIconOffsetSecondSet", 4, 0x184, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "nameAlternationY", 0, 0x18C, nullptr, { 4, -1, -1 } },
        { "nameAlternationSecondSetY", 0, 0x190, nullptr, { 4, -1, -1 } },
        { "tooltipOffset", 4, 0x194, (const void*)((long long)sub_0000000140665A70((const char*)("IntPoint"))), { 8, -1, -1 } },
        { "baseTransparency", 2, 0x19C, nullptr, { 4, -1, -1 } },
        { "mercenaryIconTooltipMouseoverDelay", 0, 0x1A0, nullptr, { 4, -1, -1 } },
        { "testPartyIcons", 1, 0x1C4, nullptr, { 1, -1, -1 } },
        { "allyPlayerFontColor", 4, 0x1A4, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { "allyNPCFontColor", 4, 0x1B4, (const void*)((long long)sub_0000000140665A70((const char*)("D2WinFontColor"))), { 0x10, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static HireablesPanel_00000001401A47B0 s_tType("HireablesPanel", ((long long)sub_0000000140665A70((const char*)("Panel"))), s_aProperties);
    return &s_tType;
}
