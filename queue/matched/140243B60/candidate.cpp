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
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
struct Record_14008A210;
Record_14008A210* sub_000000014008A210(uint8_t nVersion, int nId);   // 0x000000014008A210
int ITEMS_GetFileIndex(Unit*); // 0x14022CEE0
struct Record_14008A1A0;
Record_14008A1A0* sub_000000014008A1A0(uint8_t nVersion, int nId);   // 0x000000014008A1A0

// 0x140243B60
int sub_0000000140243B60(Unit* item)
{
    D2ItemsTxt* base = ((D2ItemsTxt*)sub_0000000140214DE0(item ? item->tableIndex : 0, !item ? 0xffffffffu : item->classId));
    if (base && base->field_1B8 > 0)
        return base->field_1B8;
    if (!item || item->type != 4 || !item->data)
        return 0;
    switch (item->data->quality) {
    case 5: {
        int id = ITEMS_GetFileIndex(item);
        SetRecord* record = ((SetRecord*)sub_000000014008A1A0(item->tableIndex, id));
        if (record)
            return record->field_1C8;
        break;
    }
    case 7: {
        UniqueRecord* record = ((UniqueRecord*)sub_000000014008A210(item->tableIndex, item->data->fileIndex));
        if (record)
            return record->field_158;
        break;
    }
    }
    return 0;
}
