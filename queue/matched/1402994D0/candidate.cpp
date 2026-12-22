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
MonsterRecord* sub_000000014006CAE0(unsigned char, int); // 0x14006CAE0
struct Record_1402B5C00;
Record_1402B5C00* sub_00000001402B5C00(uint8_t nVersion, int bHigh, int nId);   // 0x00000001402B5C00
void* GetPlayerData(Unit*); // 0x14027D6D0

// 0x1402994D0
void* sub_00000001402994D0(Unit* unit)
{
    if (!unit || unit->type != 1)
        return nullptr;
    MonsterRecord* record = sub_000000014006CAE0(unit->tableIndex, unit->classId);
    if (!record || !(record->flags & 1)) {
        if (unit->type != 1)
            return nullptr;
        MonsterInfo* info = ((MonsterInfo*)sub_00000001402B5C00(unit->tableIndex, unit->tableIndex != 1, unit->classId));
        if (!info || !info->enabled)
            return nullptr;
    }
    return GetPlayerData(unit);
}
