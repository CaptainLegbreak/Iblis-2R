struct D2UnitStrc {
    int type;
    int classId;
    unsigned char reserved[284];
    unsigned int dwFlagEx;
    unsigned int secondaryFlags;
    unsigned char padding[145];
    unsigned char tableIndex;
};
D2UnitStrc* sub_0000000140076480(D2UnitStrc*); // 0x140076480
void sub_00000001400D0DB0(D2UnitStrc*, int, int); // 0x1400D0DB0

// 0x1401CF820
int sub_00000001401CF820(D2UnitStrc* unit)
{
    D2UnitStrc* target = sub_0000000140076480(unit);
    if (!target)
        return 0;
    if (unit)
        unit->dwFlagEx |= 0x40;
    sub_00000001400D0DB0(target, 5, 0);
    return 1;
}
