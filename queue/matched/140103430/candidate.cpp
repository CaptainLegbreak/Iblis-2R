// Labelled unsigned32 local ClassId representation; null all-ones cast to canonical signed lookup. Real inputs retained.
struct Record_1400C5F30
{
    char _00[0x58];
    short n58;                          // 0x58
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30

struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500

struct Target_140103430;
void sub_00000001400CAD10(void* pTarget, int n58, int nKind, int nThird, int nFourth, int nFifth, int nSixth);   // 0x00000001400CAD10

struct Unit_140103430
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1BD - 0x08];
    unsigned char nVersion;                 // 0x1BD
};

// Full primary Client/UNIT/Missile.cpp5639 prefix identity; modern target ends after overlay, old continuation absent.
// Applies the unit's record amount to the target when the unit has an owner; always returns 1.
// 0x0000000140103430
int sub_0000000140103430(Unit_140103430* pUnit, Target_140103430* pTarget)
{
    unsigned nClassId;
    unsigned char nVersion;
    if (!pUnit)
    {
        nClassId = ~0u;
        nVersion = 0;
    }
    else
    {
        nVersion = pUnit->nVersion;
        nClassId = (unsigned)pUnit->dwClassId;
    }
    Record_1400C5F30* pRecord = sub_00000001400C5F30(nVersion, static_cast<int>(nClassId));
    if (pRecord && sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pUnit)) && pTarget && pRecord->n58 > 0)
        sub_00000001400CAD10(pTarget, pRecord->n58, 2, 0, 0, 0, 0);
    return 1;
}
