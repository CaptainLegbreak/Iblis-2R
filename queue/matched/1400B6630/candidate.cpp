#include "D2Assert.h"
struct Record_1400C5F30 { char unknown[0x4E]; short nState; char gap[0x1B4-0x50]; unsigned char bRequireTarget; char tail[0x1CC-0x1B5]; };
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId); // 0x00000001400C5F30
struct Unit_140067500;
struct Unit_1400EE480;
struct Unit { int nType; int nClassId; char gap[0x124-8]; unsigned int dwFlags; char tail[0x1BD-0x128]; unsigned char nVersion; };
Unit* sub_0000000140067500(Unit_140067500* pUnit); // 0x0000000140067500
bool sub_000000014010FA00(Unit* pUnit, Unit* pTarget); // 0x000000014010FA00
// iblis: differs original testsAL afterthiscall; previous declaration ignored its boolean result
void sub_000000014010FEA0(Unit_1400EE480* pUnit);   // 0x000000014010FEA0
// 0x00000001400B6630
void sub_00000001400B6630(Unit_140067500* pInput)
{
    Unit* pUnit = sub_0000000140067500(pInput);
    if (pUnit)
    {
        D2_ASSERT(pUnit->nType == 3);
        if (pUnit->dwFlags & 0x200000)
        {
            Record_1400C5F30* pRecord = sub_00000001400C5F30(pUnit->nVersion, pUnit->nClassId);
            sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pUnit));
            if (pRecord && (!pRecord->bRequireTarget || sub_000000014010FA00(pUnit, nullptr)))
                sub_000000014010FEA0(reinterpret_cast<Unit_1400EE480*>(pUnit));
        }
    }
}
