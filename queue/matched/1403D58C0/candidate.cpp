struct MonsterData {
    unsigned char reserved[26];
    unsigned short flags;
};
struct Unit {
    int type;
    unsigned char reserved[12];
    MonsterData* data;
};
void sub_00000001403D4E70(Unit*, int); // 0x1403D4E70
void sub_00000001403D5290(Unit*, unsigned char, int); // 0x1403D5290

// 0x1403D58C0
void sub_00000001403D58C0(Unit* unit, unsigned char index, int value)
{
    if (unit && unit->type == 1 && value) {
        if (unit->data)
            unit->data->flags |= 32;
        sub_00000001403D4E70(unit, 100);
        sub_00000001403D5290(unit, index, value);
    }
}
