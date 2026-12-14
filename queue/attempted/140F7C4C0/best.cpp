struct Time_140F7C4C0
{
    double fValue;

    Time_140F7C4C0() {}
    Time_140F7C4C0(const Time_140F7C4C0& tOther) : fValue(tOther.fValue) {}
};

struct Range_140F7C4C0
{
    double fStart;
    double fEnd;
};

struct Clock_140F7C4C0
{
    char pad00[0x08];
    Time_140F7C4C0 tNow;            // 0x08

    // 0x0000000141047DD0
    bool sub_0000000141047DD0();
    // 0x0000000141048030
    Time_140F7C4C0 sub_0000000141048030();
};

Range_140F7C4C0 sub_0000000140F79F60(Clock_140F7C4C0* pClock);   // 0x0000000140F79F60
void sub_0000000140F7C670(void* pObject);   // 0x0000000140F7C670
void sub_00000001407F3520(void* pMember);   // 0x00000001407F3520

struct Object_140F7C4C0
{
    char pad000[0x160];
    Clock_140F7C4C0 tClock;         // 0x160
    char pad170[0x1F0 - 0x170];
    Range_140F7C4C0 tRange;         // 0x1F0
    char pad200[0x238 - 0x200];
    char tMember238[8];             // 0x238
};

// 0x0000000140F7C4C0
bool sub_0000000140F7C4C0(Object_140F7C4C0* pThis)
{
    if (pThis->tClock.sub_0000000141047DD0())
    {
        pThis->tClock.tNow = pThis->tClock.sub_0000000141048030();
        pThis->tRange = sub_0000000140F79F60(&pThis->tClock);
        sub_0000000140F7C670(pThis);
    }
    sub_00000001407F3520(pThis->tMember238);
    return true;
}
