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

// 0x1401C3800
int sub_00000001401C3800(D2UnitStrc* unit)
{
    if (!sub_0000000140076480(unit))
        return 0;
    if (unit)
        unit->secondaryFlags &= ~0x40000u;
    return 1;
}
