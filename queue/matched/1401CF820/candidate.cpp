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
void sub_00000001400D0DB0(D2UnitStrc*, int, int); // 0x1400D0DB0

// 0x1401CF820
int sub_00000001401CF820(D2UnitStrc* unit)
{
    D2UnitStrc* target = ((D2UnitStrc*)sub_0000000140076480((Unit_140076480*)unit));
    if (!target)
        return 0;
    if (unit)
        unit->dwFlagEx |= 0x40;
    sub_00000001400D0DB0(target, 5, 0);
    return 1;
}
