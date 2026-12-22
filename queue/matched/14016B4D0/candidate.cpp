struct Settings_077F30
{
    char pad0[0x18];
    float f18;
    char pad1C[0x40];
    unsigned char n5C;                      // 0x5C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};

extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
bool sub_00000001400A03E0(int nFeature);   // 0x00000001400A03E0
bool sub_00000001402CB910(unsigned char nMode, int nKind);   // 0x00000001402CB910
bool UI_HasAdvancedStashRegistrationForItemClass(unsigned int nClass);   // 0x000000014016C970

// True when feature 0x18 is on, the current mode allows kind 2, and the unit's class (or -1 without a unit) passes.
// 0x000000014016B4D0
bool sub_000000014016B4D0(D2UnitStrc* pUnit)
{
    if (!sub_00000001400A03E0(0x18))
        return false;

    if (!sub_00000001402CB910(g_0000000141E11688->n5C, 2))
        return false;

    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;

    if (!UI_HasAdvancedStashRegistrationForItemClass(nClassId))
        return false;

    return true;
}
