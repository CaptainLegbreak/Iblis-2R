struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
void sub_000000014027F320(Unit*, int); // 0x14027F320

// 0x1403533B0
int sub_00000001403533B0(void*, Unit* unit, void*, int phase)
{
    if (phase != 1)
        return 3;
    if (unit && !unit->type && unit->mode == 3)
        sub_000000014027F320(unit, 2);
    return 0;
}
