#include <cstdint>

struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct MonsterRecord {
    unsigned char reserved[63];
    unsigned char flags;
};
struct MonsterInfo {
    unsigned char reserved[12];
    int enabled;
};
MonsterRecord* sub_00000001400670E0(unsigned char, int); // 0x1400670E0
struct Record_14026DE80;
Record_14026DE80* sub_000000014026DE80(uint8_t nVersion, int bHigh, int nId);   // 0x000000014026DE80
void* GetPlayerData(Unit*); // 0x140236970

// 0x1402517B0
void* sub_00000001402517B0(Unit* unit)
{
    if (!unit || unit->type != 1)
        return nullptr;
    MonsterRecord* record = sub_00000001400670E0(unit->tableIndex, unit->classId);
    if (!record || !(record->flags & 1)) {
        if (unit->type != 1)
            return nullptr;
        MonsterInfo* info = ((MonsterInfo*)sub_000000014026DE80(unit->tableIndex, unit->tableIndex != 1, unit->classId));
        if (!info || !info->enabled)
            return nullptr;
    }
    return GetPlayerData(unit);
}
