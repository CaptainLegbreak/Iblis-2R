#include "D2Assert.h"

struct Record_1401C1D70
{
    char pad0[0x54];
    int nValue;   // 0x54
};

// 0x00000001401C1D70
int sub_00000001401C1D70(Record_1401C1D70* pRecord)
{
    D2_ASSERT(pRecord);
    pRecord->nValue = 0;
    return 1;
}
