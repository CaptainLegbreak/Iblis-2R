struct MonsterData {
    unsigned char reserved[26];
    unsigned short flags;
};
struct Unit {
    int type;
    unsigned char reserved[12];
    MonsterData* data;
};
void sub_00000001403D8530(Unit*, int); // 0x1403D8530
void MONSTERUNIQUE_ApplyMonsterPenalty(Unit*, int, int); // 0x1403D8960

// 0x1403D9010
void sub_00000001403D9010(Unit* unit, int index, int value)
{
    if (unit && unit->type == 1 && value) {
        if (unit->data)
            unit->data->flags |= 32;
        sub_00000001403D8530(unit, 100);
        MONSTERUNIQUE_ApplyMonsterPenalty(unit, index, value);
    }
}
