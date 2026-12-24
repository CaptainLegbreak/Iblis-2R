struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380

// 0x140308180
int sub_0000000140308180(void*, Unit* unit, void*, int phase)
{
    if (phase != 1)
        return 3;
    if (unit && !unit->type && unit->mode == 3)
        UNITS_ChangeAnimMode(unit, 2);
    return 0;
}
