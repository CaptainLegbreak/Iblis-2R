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
UnitRecord* sub_000000014006E750(unsigned char, int); // 0x14006E750
MonsterRecord* sub_00000001400670E0(unsigned char, int); // 0x1400670E0

// 0x14036AAF0
int sub_000000014036AAF0(Unit* unit)
{
    if (unit) {
        if (unit->type == 0) {
            UnitRecord* player = sub_000000014006E750(unit->tableIndex, unit->classId);
            if (player)
                return player->speed * 256;
        } else if (unit->type == 1) {
            MonsterRecord* monster = sub_00000001400670E0(unit->tableIndex, unit->classId);
            if (monster)
                return monster->speed * 256;
        }
    }
    return 6 * 256;
}
