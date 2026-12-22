struct D2UnitStrc {
    int type;
    int classId;
    unsigned char reserved[284];
    unsigned int dwFlagEx;
    unsigned int secondaryFlags;
    unsigned char padding[145];
    unsigned char tableIndex;
};
struct Room_140076480;
struct Unit_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480* pUnit);   // 0x0000000140076480

// 0x1401C3800
int sub_00000001401C3800(D2UnitStrc* unit)
{
    if (!((D2UnitStrc*)sub_0000000140076480((Unit_140076480*)unit)))
        return 0;
    if (unit)
        unit->secondaryFlags &= ~0x40000u;
    return 1;
}
