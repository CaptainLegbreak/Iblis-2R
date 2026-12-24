struct Unit {
    int type;
};
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0
void sub_00000001403D8960(Unit*, unsigned char, int); // 0x1403D8960

// 0x1403D8FB0
void sub_00000001403D8FB0(Unit* unit, unsigned char index, int value)
{
    if (unit && unit->type == 1 && value) {
        STATLIST_SetUnitStat(unit, 16, -70, 0);
        sub_00000001403D8960(unit, index, value);
    }
}
