#include "D2Assert.h"
struct Record_1400DD730 { char unknown[0x4E]; short nState; char gap[0x1B4-0x50]; unsigned char bRequireTarget; char tail[0x1CC-0x1B5]; };
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId); // 0x00000001400DD730
struct Unit_14006EC60;
struct Unit_0000000140130B20;
struct Unit { int nType; int nClassId; char gap[0x124-8]; unsigned int dwFlags; char tail[0x1BD-0x128]; unsigned char nVersion; };
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit); // 0x000000014006EC60
bool sub_0000000140130EF0(Unit* pUnit, Unit* pTarget); // 0x0000000140130EF0
// iblis: differs original testsAL afterthiscall; previous declaration ignored its boolean result
void sub_0000000140131390(Unit_0000000140130B20* pUnit);   // 0x0000000140131390
// 0x00000001400CDBC0
void sub_00000001400CDBC0(Unit_14006EC60* pInput)
{
    Unit* pUnit = sub_000000014006EC60(pInput);
    if (pUnit)
    {
        D2_ASSERT(pUnit->nType == 3);
        if (pUnit->dwFlags & 0x200000)
        {
            Record_1400DD730* pRecord = sub_00000001400DD730(pUnit->nVersion, pUnit->nClassId);
            sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(pUnit));
            if (pRecord && (!pRecord->bRequireTarget || sub_0000000140130EF0(pUnit, nullptr)))
                sub_0000000140131390(reinterpret_cast<Unit_0000000140130B20*>(pUnit));
        }
    }
}
