struct Unit {
    int type;
};
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x0000000140254410
void sub_00000001403D5290(Unit*, unsigned char, int); // 0x1403D5290

// 0x1403D5860
void sub_00000001403D5860(Unit* unit, unsigned char index, int value)
{
    if (unit && unit->type == 1 && value) {
        STATLIST_SetUnitStat(unit, 16, -70, 0);
        sub_00000001403D5290(unit, index, value);
    }
}
