struct D2StatListStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0x8];
    int mode;                               // 0x00C
    char p010[0x114];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
};

void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn); // 0x00000001402554A0
struct Unit_140185C60;
int sub_0000000140255B30(Unit_140185C60* pUnit, int nState); // 0x0000000140255B30
void UnitUpdateAnimRateAndVel(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140238EB0

inline bool SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->dwFlagEx & 0x10000)
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

// The end of Holy Freeze on a unit.
// 0x0000000140348830
void SKILLS_CurseStateCallback_HolyFreeze(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList)
{
    if (SUNIT_IsDead(pUnit) && sub_0000000140255B30(reinterpret_cast<Unit_140185C60*>(pUnit), nState))
        return;
    sub_00000001402554A0(pUnit, nState, 0);
    if (!SUNIT_IsDead(pUnit))
        sub_00000001402554A0(pUnit, 107, 0);

    UnitUpdateAnimRateAndVel(pUnit, "", 0);
}
