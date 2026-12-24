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
    unsigned char reserved[10];
    unsigned char bodyLoc1;
    unsigned char bodyLoc2;
};
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
ItemTypeRecord* sub_0000000140226B90(unsigned char, int); // 0x140226B90

// 0x140228B50
int sub_0000000140228B50(Unit* item, int slot)
{
    if (!item || item->type != 4)
        return 0;
    D2ItemsTxt* record = ((D2ItemsTxt*)sub_0000000140214DE0(item->tableIndex, item->classId));
    D2_ASSERT(record);
    int type = record->itemType;
    ItemTypeRecord* data = sub_0000000140226B90(item->tableIndex, type);
    unsigned char first, second;
    if (!data) {
        first = 0;
        second = 0;
    } else {
        first = data->bodyLoc1;
        second = data->bodyLoc2;
    }
    if (first == slot || second == slot)
        return 1;
    if (slot == 11 || slot == 12) {
        if (first == 4 || second == 4 || first == 5 || second == 5)
            return 1;
    }
    return 0;
}
