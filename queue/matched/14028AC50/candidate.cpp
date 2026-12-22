#include <cstdint>

struct ItemData {
    int quality;
    unsigned char reserved[48];
    int fileIndex;
};
struct Unit {
    int type;
    int classId;
    unsigned char reserved[8];
    ItemData* data;
    unsigned char padding[421];
    unsigned char tableIndex;
};
struct D2ItemsTxt {
    unsigned char reserved[440];
    int field_1B8;
};
struct UniqueRecord {
    unsigned char reserved[344];
    int field_158;
};
struct SetRecord {
    unsigned char reserved[456];
    int field_1C8;
};
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
struct Record_14009A910;
Record_14009A910* sub_000000014009A910(uint8_t nVersion, int nId);   // 0x000000014009A910
int ITEMS_GetFileIndex(Unit*); // 0x140273B40
struct Record_14009A8A0;
Record_14009A8A0* sub_000000014009A8A0(uint8_t nVersion, int nId);   // 0x000000014009A8A0

// 0x14028AC50
int sub_000000014028AC50(Unit* item)
{
    D2ItemsTxt* base = ((D2ItemsTxt*)sub_000000014025BCE0(item ? item->tableIndex : 0, !item ? 0xffffffffu : item->classId));
    if (base && base->field_1B8 > 0)
        return base->field_1B8;
    if (!item || item->type != 4 || !item->data)
        return 0;
    switch (item->data->quality) {
    case 5: {
        int id = ITEMS_GetFileIndex(item);
        SetRecord* record = ((SetRecord*)sub_000000014009A8A0(item->tableIndex, id));
        if (record)
            return record->field_1C8;
        break;
    }
    case 7: {
        UniqueRecord* record = ((UniqueRecord*)sub_000000014009A910(item->tableIndex, item->data->fileIndex));
        if (record)
            return record->field_158;
        break;
    }
    }
    return 0;
}
