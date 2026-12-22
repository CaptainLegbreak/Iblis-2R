#include "D2Assert.h"

struct Data_1402DD340
{
    char unk0x00[0x80];
    float fValue80;                         // 0x80
    float fValue84;                         // 0x84
};

struct Unit_1402DD340
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x34];
    Data_1402DD340* pData;                  // 0x38
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param1_1402DD340 { int value; };
// Sets both floats at 0x80 and 0x84 of the unit's data at 0x38 to the low 6 bits of nValue (the unit must exist and
// not be of type 5).
// 0x00000001402DD340
void sub_00000001402DD340(Unit_1402DD340* pUnit, Param1_1402DD340 nValue_p)
{
    int nValue = nValue_p.value;
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Data_1402DD340* pData = pUnit->pData;
    if (pData)
    {
        float fValue = (unsigned char)(nValue & 0x3F);
        pData->fValue80 = fValue;
        pData->fValue84 = fValue;
    }
}
