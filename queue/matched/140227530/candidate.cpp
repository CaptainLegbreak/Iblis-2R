#include "D2Assert.h"
#include <cstdint>

struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct D2ItemsTxt {
    unsigned char reserved[302];
    short itemType;
};
struct ItemTypeRecord {
    unsigned char reserved[34];
    unsigned char field_22;
};
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
ItemTypeRecord* sub_0000000140226B90(unsigned char, int); // 0x140226B90

// 0x140227530
unsigned char sub_0000000140227530(Unit* item)
{
    if (!item || item->type != 4)
        return 0;
    D2ItemsTxt* record = ((D2ItemsTxt*)sub_0000000140214DE0(item->tableIndex, item->classId));
    D2_ASSERT(record);
    int type = record->itemType;
    ItemTypeRecord* data = sub_0000000140226B90(item->tableIndex, type);
    return data ? data->field_22 : 0;
}
