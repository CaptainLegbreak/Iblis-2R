struct D2UnitStrc {
    int type;
    int classId;
    unsigned char reserved[284];
    unsigned int dwFlagEx;
    unsigned int secondaryFlags;
    unsigned char padding[145];
    unsigned char tableIndex;
};
struct Room_14006C8A0;
struct Unit_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit);   // 0x000000014006C8A0
void sub_00000001400B96B0(D2UnitStrc*, int, int); // 0x1400B96B0

// 0x14018D3B0
int sub_000000014018D3B0(D2UnitStrc* unit)
{
    D2UnitStrc* target = ((D2UnitStrc*)sub_000000014006C8A0((Unit_14006C8A0*)unit));
    if (!target)
        return 0;
    if (unit)
        unit->dwFlagEx |= 0x40;
    sub_00000001400B96B0(target, 5, 0);
    return 1;
}
