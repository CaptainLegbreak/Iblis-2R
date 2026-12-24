
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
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
struct Record_14026DE80 {
    unsigned char reserved[12];
    int enabled;
};
struct MonStatsRecord_140273F80 {
    unsigned char reserved[4];
    bool enabled : 1;
};
Record_14026DE80* sub_000000014026DE80(unsigned char, int, int); // 0x14026DE80
MonStatsRecord_140273F80* sub_0000000140274000(unsigned char, int); // 0x140274000
MonStatsRecord_140273F80* sub_0000000140273F80(unsigned char, short); // 0x140273F80

// 0x14011EB20
bool sub_000000014011EB20(Unit* unit)
{
    if (!unit || unit->type != 1)
        return false;
    Record_14026DE80* info = sub_000000014026DE80(unit->tableIndex, unit->tableIndex != 1, unit->classId);
    if (!info || !info->enabled)
        return false;
    if (unit->type != 1)
        return false;
    MonStatsRecord_140273F80* stats;
    MonsterData* data = unit->monsterData;
    if (data && (data->typeFlags & 2))
        stats = sub_0000000140274000(unit->tableIndex, data->superUniqueId);
    else
        stats = sub_0000000140273F80(unit->tableIndex, (short)unit->classId);
    if (!stats || !LoadB(stats->enabled))
        return false;
    return true;
}
