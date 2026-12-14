#include "D2Assert.h"

struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct Record_14025BCE0 {
    unsigned char reserved[0xEC];
    int nValue;                     // 0xEC
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char, unsigned int); // 0x14025BCE0

// Returns the item's ItemsTxt dword at +0xEC; asserts on a null unit, a non-item unit or a missing record.
// 0x00000001402727B0
int sub_00000001402727B0(Unit* item)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    Record_14025BCE0* record = sub_000000014025BCE0(item->tableIndex, item->classId);
    D2_ASSERT(record);
    return record->nValue;
}
