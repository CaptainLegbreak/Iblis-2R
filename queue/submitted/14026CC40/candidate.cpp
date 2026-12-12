#include "D2Assert.h"

struct sub_14026CC40_Record
{
    char pad0[0x6];
    unsigned short wUnk6;
};

// 0x000000014026CC40
int sub_000000014026CC40(sub_14026CC40_Record* pRecord)
{
    D2_ASSERT(pRecord);
    return pRecord->wUnk6;
}
