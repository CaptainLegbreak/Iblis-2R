struct MonsterData {
    unsigned char reserved[64];
    int value;
    int index;
};
struct Unit {
    int type;
    int classId;
    unsigned char padding[8];
    MonsterData* monster;
    unsigned char reserved[421];
    unsigned char tableIndex;
};
struct MonsterRecord {
    unsigned char reserved[62];
    unsigned char flags;
};
MonsterRecord* sub_00000001400670E0(unsigned char, int); // 0x1400670E0

// 0x1403543E0
int sub_00000001403543E0(Unit* unit, int index, int value)
{
    if (!unit || unit->type != 1 || index >= 5)
        return 0;
    MonsterRecord* record = sub_00000001400670E0(unit->tableIndex, unit->classId);
    int flag = record ? record->flags & 1 : 0;
    if (!flag || unit->type != 1 )
        return 0;
    MonsterData* data = unit->monster;
    if (!data)
        return 0;
    data->index = index;
    data->value = value;
    return 1;
}
