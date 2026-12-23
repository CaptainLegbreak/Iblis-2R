// The PlayerLoaderWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141736FA0[];   // 0x0000000141736FA0

struct PlayerLoaderWidget_00000001404E0450 : EnumType_000000014014D5A0
{
    PlayerLoaderWidget_00000001404E0450(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141736FA0;
    }
    ~PlayerLoaderWidget_00000001404E0450()
    {
        pVtbl = g_0000000141736FA0;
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
// 0x00000001404E0450
EnumType_000000014014D5A0* sub_00000001404E0450()
{
    static Property_1401F0850 s_aProperties[] = {
        { nullptr, 0, 0, (const void*)((long long)sub_0000000140665A70((const char*)("PLAYER_CLASS"))), { 4, -1, -1 } },
        { "position", 4, 0xD40, (const void*)((long long)sub_0000000140665A70((const char*)("bcVec3"))), { 0xC, -1, -1 } },
        { "yawDegrees", 2, 0xD4C, nullptr, { 4, -1, -1 } },
        { "scale", 2, 0xD50, nullptr, { 4, -1, -1 } },
        { "animation", 3, 0xD58, nullptr, { 0x28, -1, -1 } },
        { "animationSpeed", 2, 0xD80, nullptr, { 4, -1, -1 } },
        { "leftHand", 3, 0xD88, nullptr, { 0x28, -1, -1 } },
        { "rightHand", 3, 0xDB0, nullptr, { 0x28, -1, -1 } },
        { "head", 3, 0xDD8, nullptr, { 0x28, -1, -1 } },
        { "shield", 3, 0xE00, nullptr, { 0x28, -1, -1 } },
        { "torso", 5, 0xE28, (const void*)((long long)sub_0000000140665A70((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "legs", 5, 0xE2C, (const void*)((long long)sub_0000000140665A70((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "rightArm", 5, 0xE30, (const void*)((long long)sub_0000000140665A70((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "leftArm", 5, 0xE34, (const void*)((long long)sub_0000000140665A70((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "spec1", 5, 0xE38, (const void*)((long long)sub_0000000140665A70((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "spec2", 5, 0xE3C, (const void*)((long long)sub_0000000140665A70((const char*)("PlayerComponentVariant"))), { 4, -1, -1 } },
        { "captureInView", 0, 0xE44, nullptr, { 4, -1, -1 } },
        { "moveAlways", 1, 0xE4C, nullptr, { 1, -1, -1 } },
        { "triggerReload", 1, 0xE40, nullptr, { 1, -1, -1 } },
        { nullptr, 0, 0, nullptr, {} },
    };
    static PlayerLoaderWidget_00000001404E0450 s_tType("PlayerLoaderWidget", ((long long)sub_0000000140665A70((const char*)("Widget"))), s_aProperties);
    return &s_tType;
}
