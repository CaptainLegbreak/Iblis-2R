#include <cstdint>

struct StatList;
struct StatRecord;
struct Unit {
    int type;
    int classId;
    unsigned char reserved[128];
    StatList* stats;
    unsigned char padding[301];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400DD5D0(unsigned char, int); // 0x1400DD5D0
int sub_000000014020BB70(StatList*, int, StatRecord*); // 0x14020BB70

struct D2ItemsTxt {
    unsigned char reserved[289];
    unsigned char durability;
    unsigned char noDurability;
};
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
int sub_000000014020FB70(Unit*); // 0x14020FB70

// 0x14022BB30
int sub_000000014022BB30(Unit* unit)
{
    if (!unit || unit->type != 4)
        return 0;
    D2ItemsTxt* item = ((D2ItemsTxt*)sub_0000000140214DE0(unit->tableIndex, unit->classId));
    if (!item || item->noDurability || item->durability <= 0 || !sub_000000014020FB70(unit))
        return 0;
    StatList* stats = unit->stats;
    if (stats) {
        StatRecord* record = sub_00000001400DD5D0(unit->tableIndex, 152);
        if (record && sub_000000014020BB70(stats, 152 << 16, record) > 0)
            return 0;
    }
    return 1;
}
