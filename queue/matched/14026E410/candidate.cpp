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
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
ItemTypeRecord* sub_000000014026DAD0(unsigned char, int); // 0x14026DAD0

// 0x14026E410
unsigned char sub_000000014026E410(Unit* item)
{
    if (!item || item->type != 4)
        return 0;
    D2ItemsTxt* record = ((D2ItemsTxt*)sub_000000014025BCE0(item->tableIndex, item->classId));
    int type = -1;
    if (record)
        type = record->itemType;
    ItemTypeRecord* data = sub_000000014026DAD0(item->tableIndex, type);
    return data ? data->field_22 : 0;
}
