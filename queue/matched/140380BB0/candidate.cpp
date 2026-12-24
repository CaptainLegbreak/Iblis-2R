#include "D2Assert.h"
struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct Record_140214DE0 {
    unsigned char reserved[302];
    short wType;
};
struct ItemTypeRecord {
    unsigned char reserved[21];
    unsigned char field_15;
};
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int); // 0x140214DE0
ItemTypeRecord* sub_0000000140226B90(unsigned char, int); // 0x140226B90
unsigned short sub_000000014022EFB0(Unit* item);   // 0x000000014022EFB0
int ITEMS_RollRareItemNew(Unit* pItem, void* pArg);   // 0x000000014037FE00
int sub_0000000140380470(Unit* pItem, void* pArg);   // 0x0000000140380470

// 0x0000000140380BB0
int sub_0000000140380BB0(Unit* item, void* pArg)
{
    if (!item || item->type != 4)
        return 0;
    Record_140214DE0* record = sub_0000000140214DE0(item->tableIndex, item->classId);
    D2_ASSERT(record);
    int type = record->wType;
    ItemTypeRecord* data = sub_0000000140226B90(item->tableIndex, type);
    if (!data || !data->field_15)
        return 0;
    if (sub_000000014022EFB0(item) >= 1)
        return ITEMS_RollRareItemNew(item, pArg);
    return sub_0000000140380470(item, pArg);
}
