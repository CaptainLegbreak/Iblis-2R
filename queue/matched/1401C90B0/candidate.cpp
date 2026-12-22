// The SkillSelectButtonWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014171FAF0[];   // 0x000000014171FAF0

struct SkillSelectButtonWidget_00000001401C90B0 : EnumType_000000014014D5A0
{
    SkillSelectButtonWidget_00000001401C90B0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014171FAF0;
    }
    ~SkillSelectButtonWidget_00000001401C90B0()
    {
        pVtbl = g_000000014171FAF0;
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
// 0x00000001401C90B0
EnumType_000000014014D5A0* sub_00000001401C90B0()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("SkillSelectButtonSide"))), { 4, -1, -1 } },
        { "skillButton", 5, 0xB18, (const void*)((long long)sub_0000000140665A70((const char*)("SKILL_BUTTON"))), { 4, -1, -1 } },
        { "normalTint", 4, 0xA8C, (const void*)((long long)sub_0000000140665A70((const char*)("Color"))), { 0x10, -1, -1 } },
        { "auraTint", 4, 0xA9C, (const void*)((long long)sub_0000000140665A70((const char*)("Color"))), { 0x10, -1, -1 } },
        { "notEnoughManaTint", 4, 0xAAC, (const void*)((long long)sub_0000000140665A70((const char*)("Color"))), { 0x10, -1, -1 } },
        { "cooldownTint", 4, 0xABC, (const void*)((long long)sub_0000000140665A70((const char*)("Color"))), { 0x10, -1, -1 } },
        { "inTownTint", 4, 0xACC, (const void*)((long long)sub_0000000140665A70((const char*)("Color"))), { 0x10, -1, -1 } },
        { "invalidTint", 4, 0xADC, (const void*)((long long)sub_0000000140665A70((const char*)("Color"))), { 0x10, -1, -1 } },
        { "skillIconFilenames", 3, 0xB20, nullptr, { 0x28, 9, 0xC88 } },
        { "tooltipPadding", 0, 0xC8C, nullptr, { 4, -1, -1 } },
        { "alwaysGetAlt", 1, 0xC90, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static SkillSelectButtonWidget_00000001401C90B0 s_tType("SkillSelectButtonWidget", ((long long)sub_0000000140665A70((const char*)("ButtonWidget"))), s_aProperties);
    return &s_tType;
}
