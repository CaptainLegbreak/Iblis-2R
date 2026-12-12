struct Unit {
    int type;
    int classId;
    unsigned char reserved[437];
    unsigned char tableIndex;
};
struct UnitRecord {
    unsigned char reserved[60];
    unsigned char speed;
};
struct MonsterRecord {
    unsigned char reserved[104];
    short speed;
};
UnitRecord* sub_0000000140078690(unsigned char, int); // 0x140078690
MonsterRecord* sub_000000014006CAE0(unsigned char, int); // 0x14006CAE0

// 0x1403B6820
int sub_00000001403B6820(Unit* unit)
{
    if (unit) {
        if (unit->type == 0) {
            UnitRecord* player = sub_0000000140078690(unit->tableIndex, unit->classId);
            if (player)
                return player->speed * 256;
        } else if (unit->type == 1) {
            MonsterRecord* monster = sub_000000014006CAE0(unit->tableIndex, unit->classId);
            if (monster)
                return monster->speed * 256;
        }
    }
    return 6 * 256;
}
