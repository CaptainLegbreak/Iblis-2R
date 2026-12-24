#include "D2Assert.h"

struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct Record_140214DE0 {
    unsigned char reserved[0xEC];
    int nValue;                     // 0xEC
};
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int); // 0x140214DE0

// Returns the item's ItemsTxt dword at +0xEC; asserts on a null unit, a non-item unit or a missing record.
// 0x000000014022BAA0
int sub_000000014022BAA0(Unit* item)
{
    D2_ASSERT(item);
    D2_ASSERT(item->type == 4);
    Record_140214DE0* record = sub_0000000140214DE0(item->tableIndex, item->classId);
    D2_ASSERT(record);
    return record->nValue;
}
