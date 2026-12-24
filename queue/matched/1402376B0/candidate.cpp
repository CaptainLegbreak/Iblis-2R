#include "D2Assert.h"
struct ObjectTxt_14038D2A0
{
    char _unk0x00[0x90];
    int nSizeX, nSizeY;
};
struct ObjectData_14038D2A0
{
    ObjectTxt_14038D2A0* pObjectTxt;
    char _unk0x08[0x10];
    int n18;
};
struct D2UnitStrc
{
    int dwUnitType;
    unsigned int dwClassId;
    char _unk0x08[8];
    ObjectData_14038D2A0* pObjectData;
    char _unk0x18[0x1A5];
    unsigned char tableIndex;
};
struct Linked_140067150
{
    char aData[0x128];
};
struct Record_1400C5F30
{
    char aData[0x1CC];
};
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex); // 0x0000000140067150
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);    // 0x00000001400C5F30
// D2MOO Units.cpp UNITS_GetUnitSizeY, with version-aware table lookups.
// 0x00000001402376B0
int sub_00000001402376B0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    const unsigned char nVersion = pUnit->tableIndex;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return 2;
    case 1: {
        Linked_140067150* pRecord = sub_0000000140067150(nVersion, pUnit->dwClassId);
        if (pRecord)
            return (signed char)pRecord->aData[9];
        return 0;
    }
    case 2:
        return pUnit->pObjectData->pObjectTxt->nSizeY;
    case 4:
        return 1;
    case 3: {
        Record_1400C5F30* pRecord = sub_00000001400C5F30(nVersion, pUnit->dwClassId);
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
