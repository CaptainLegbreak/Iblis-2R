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
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10

struct D2ItemsTxt {
    unsigned char reserved[289];
    unsigned char durability;
    unsigned char noDurability;
};
struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
int sub_0000000140256330(Unit*); // 0x140256330

// 0x140272840
int sub_0000000140272840(Unit* unit)
{
    if (!unit || unit->type != 4)
        return 0;
    D2ItemsTxt* item = ((D2ItemsTxt*)sub_000000014025BCE0(unit->tableIndex, unit->classId));
    if (!item || item->noDurability || item->durability <= 0 || !sub_0000000140256330(unit))
        return 0;
    StatList* stats = unit->stats;
    if (stats) {
        StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 152);
        if (record && sub_0000000140250F10(stats, 152 << 16, record) > 0)
            return 0;
    }
    return 1;
}
