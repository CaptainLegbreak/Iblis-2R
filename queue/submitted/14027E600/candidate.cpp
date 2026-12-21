#include "D2Assert.h"
struct ObjectTxt_1403E5840
{
    char _unk0x00[0x90];
    int nSizeX, nSizeY;
};
struct ObjectData_1403E5840
{
    ObjectTxt_1403E5840* pObjectTxt;
    char _unk0x08[0x10];
    int n18;
};
struct D2UnitStrc
{
    int dwUnitType;
    unsigned int dwClassId;
    char _unk0x08[8];
    ObjectData_1403E5840* pObjectData;
    char _unk0x18[0x1A5];
    unsigned char tableIndex;
};
struct Linked_14006CB50
{
    char aData[0x128];
};
struct Record_1400DD730
{
    char aData[0x1CC];
};
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex); // 0x000000014006CB50
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);    // 0x00000001400DD730
// D2MOO Units.cpp UNITS_GetUnitSizeY, with version-aware table lookups.
// 0x000000014027E600
int sub_000000014027E600(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    const unsigned char nVersion = pUnit->tableIndex;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return 2;
    case 1: {
        Linked_14006CB50* pRecord = sub_000000014006CB50(nVersion, pUnit->dwClassId);
        if (pRecord)
            return (signed char)pRecord->aData[9];
        return 0;
    }
    case 2:
        return pUnit->pObjectData->pObjectTxt->nSizeY;
    case 4:
        return 1;
    case 3: {
        Record_1400DD730* pRecord = sub_00000001400DD730(nVersion, pUnit->dwClassId);
        if (pRecord)
            return (unsigned char)pRecord->aData[0x1B2];
        return 0;
    }
    case 5:
        return 0;
    default:
        return 0;
    }
}
