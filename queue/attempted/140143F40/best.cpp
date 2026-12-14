struct MonsterData {
    unsigned char reserved[26];
    unsigned char typeFlags;
    unsigned char reserved1B[15];
    short superUniqueId;
};
struct Unit {
    int type;
    int classId;
    unsigned char reserved08[8];
    MonsterData* monsterData;
    unsigned char reserved18[421];
    unsigned char tableIndex;
};
struct MonsterInfo {
    unsigned char reserved[12];
    int enabled;
};
struct MonsterStats {
    unsigned char reserved[4];
    bool enabled : 1;
};
MonsterInfo* sub_00000001402B5C00(unsigned char, int, int); // 0x1402B5C00
MonsterStats* sub_00000001402BC010(unsigned char, int); // 0x1402BC010
MonsterStats* sub_00000001402BBF90(unsigned char, unsigned short); // 0x1402BBF90

// 0x140143F40
bool sub_0000000140143F40(Unit* unit)
{
    if (!unit || unit->type != 1)
        return false;
    MonsterInfo* info = sub_00000001402B5C00(unit->tableIndex, unit->tableIndex != 1, unit->classId);
    if (!info || !info->enabled)
        return false;
    if (unit->type != 1)
        return false;
    MonsterStats* stats;
    MonsterData* data = unit->monsterData;
    if (data && (data->typeFlags & 2))
        stats = sub_00000001402BC010(unit->tableIndex, data->superUniqueId);
    else
        stats = sub_00000001402BBF90(unit->tableIndex, (unsigned short)unit->classId);
    if (!stats || !stats->enabled)
        return false;
    return true;
}
