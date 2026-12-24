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
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
unsigned char sub_000000014022BC50(Unit*); // 0x14022BC50
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0

// 0x14022BFB0
void sub_000000014022BFB0(Unit* item, int requested)
{
    if (!item || item->type != 4)
        return;
    unsigned char width = 0, height = 0;
    D2ItemsTxt* record = ((D2ItemsTxt*)sub_0000000140214DE0(item->tableIndex, item->classId));
    if (record) {
        width = record->width;
        height = record->height;
    }
    unsigned int area = width * height;
    int maximum = area > 6 ? 6 : area;
    if (!maximum)
        return;
    if (static_cast<unsigned int>(maximum) >= sub_000000014022BC50(item))
        maximum = sub_000000014022BC50(item);
    int count = requested > 1 ? requested : 1;
    if (count < maximum)
        maximum = count;
    if (item->type == 4 && item->data)
        item->data->flags |= 0x800;
    STATLIST_SetUnitStat(item, 194, maximum, 0);
}
