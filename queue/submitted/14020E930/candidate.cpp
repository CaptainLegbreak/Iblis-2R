#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[0x1B5];
    unsigned char nDataSet;                 // 0x1BD
};
struct Record_14006E750
{
    char p000[0x30];
    unsigned char nStr;                     // 0x30
    unsigned char nDex;                     // 0x31
    unsigned char nInt;                     // 0x32
    unsigned char nVit;                     // 0x33
    unsigned char nStamina;                 // 0x34
    unsigned char nLifeAdd;                 // 0x35
};

Record_14006E750* sub_000000014006E750(unsigned char nVersion, int nId);   // 0x000000014006E750
void sub_000000014075F420(const char* szFormat, ...);   // 0x000000014075F420

inline unsigned int UNITS_GetClassId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}

// A player's starting value of a stat, from the record of its class.
// 0x000000014020E930
int sub_000000014020E930(D2UnitStrc* pUnit, int nStatId)
{
    const int nClassId = UNITS_GetClassId(pUnit);
    const Record_14006E750* pRecord = sub_000000014006E750(UNITS_GetDataSet(pUnit), nClassId);
    if (pRecord)
    {
        switch (nStatId)
        {
        case 2:
            return pRecord->nDex;
        case 0:
            return pRecord->nStr;
        case 3:
            return pRecord->nVit;
        case 1:
            return pRecord->nInt;
        case 6:
        case 7:
            return (pRecord->nVit + pRecord->nLifeAdd) << 8;
        case 8:
        case 9:
            return pRecord->nInt << 8;
        case 10:
        case 11:
            return pRecord->nStamina << 8;
        case 12:
            return 1;
        }
        sub_000000014075F420("Invalid Base Stat Type requested");
        return 0;
    }
    D2_ASSERT(pRecord);
    return 0;
}
