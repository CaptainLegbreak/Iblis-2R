#include "D2Assert.h"

struct Record_14017BE10
{
    char pad0[0x54];
    int nValue;   // 0x54
};

// 0x000000014017BE10
int sub_000000014017BE10(Record_14017BE10* pRecord)
{
    D2_ASSERT(pRecord);
    pRecord->nValue = 0;
    return 1;
}
