#include <cstdint>

struct ItemData {
    unsigned char reserved[24];
    unsigned int flags;
};
struct Unit {
    int type;
    int classId;
    unsigned char padding[8];
    ItemData* data;
    unsigned char reserved[421];
    unsigned char tableIndex;
};
struct D2ItemsTxt {
    unsigned char reserved[286];
    unsigned char width;
    unsigned char height;
};
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
unsigned char sub_0000000140272940(Unit*); // 0x140272940
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x0000000140254410

// 0x140272C80
void sub_0000000140272C80(Unit* item, int requested)
{
    if (!item || item->type != 4)
        return;
    unsigned char width = 0, height = 0;
    D2ItemsTxt* record = ((D2ItemsTxt*)sub_000000014025BCE0(item->tableIndex, item->classId));
    if (record) {
        width = record->width;
        height = record->height;
    }
    unsigned int area = width * height;
    int maximum = area > 6 ? 6 : area;
    if (!maximum)
        return;
    if (static_cast<unsigned int>(maximum) >= sub_0000000140272940(item))
        maximum = sub_0000000140272940(item);
    int count = requested > 1 ? requested : 1;
    if (count < maximum)
        maximum = count;
    if (item->type == 4 && item->data)
        item->data->flags |= 0x800;
    STATLIST_SetUnitStat(item, 194, maximum, 0);
}
