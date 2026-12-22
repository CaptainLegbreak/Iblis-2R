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
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
ItemTypeRecord* sub_000000014026DAD0(unsigned char, int); // 0x14026DAD0

// 0x14026F960
int sub_000000014026F960(Unit* item, int slot)
{
    if (!item || item->type != 4)
        return 0;
    D2ItemsTxt* record = ((D2ItemsTxt*)sub_000000014025BCE0(item->tableIndex, item->classId));
    int type = -1;
    if (record)
        type = record->itemType;
    ItemTypeRecord* data = sub_000000014026DAD0(item->tableIndex, type);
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
