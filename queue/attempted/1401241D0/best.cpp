struct Record_1401241D0
{
    char _00[0x58];
    short nAmount;                          // 0x58
};

Record_1401241D0* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730

struct Unit;
struct Unit_14006EC60;
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60

struct Target_1401241D0;
void sub_00000001400E2380(Target_1401241D0* pTarget, int nAmount, int nKind, int nThird, int nFourth, int nFifth, int nSixth);   // 0x00000001400E2380

struct Unit_1401241D0
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1BD - 0x08];
    unsigned char nVersion;                 // 0x1BD
};

// Applies the unit's record amount to the target when the unit has an owner; always returns 1.
// 0x00000001401241D0
int sub_00000001401241D0(Unit_1401241D0* pUnit, Target_1401241D0* pTarget)
{
    int nClassId;
    unsigned char nVersion;
    if (pUnit)
    {
        nVersion = pUnit->nVersion;
        nClassId = pUnit->dwClassId;
    }
    else
    {
        nClassId = -1;
        nVersion = (unsigned char)(unsigned long long)pUnit;
    }
    Record_1401241D0* pRecord = sub_00000001400DD730(nVersion, nClassId);
    if (pRecord && sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(pUnit)) && pTarget && pRecord->nAmount > 0)
        sub_00000001400E2380(pTarget, pRecord->nAmount, 2, 0, 0, 0, 0);
    return 1;
}
