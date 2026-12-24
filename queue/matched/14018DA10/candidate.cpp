struct D2UnitStrc {
    unsigned int dwUnitType;
    unsigned int dwClassId;
    unsigned char reserved[284];
    unsigned int dwFlagEx;
    unsigned int secondaryFlags;
    unsigned char padding[145];
    unsigned char tableIndex;
};
struct Room_14006C8A0;
struct Unit_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit); // 0x14006C8A0
void sub_00000001400B96B0(D2UnitStrc*, int, int); // 0x1400B96B0

struct MonsterStats {
    unsigned char reserved[5];
    unsigned char flags;
};
MonsterStats* sub_0000000140067150(unsigned char, int); // 0x140067150

// 0x14018DA10
int sub_000000014018DA10(D2UnitStrc* unit)
{
    D2UnitStrc* target = (D2UnitStrc*)sub_000000014006C8A0((Unit_14006C8A0*)unit);
    if (!target || target->dwUnitType != 1)
        return 0;
    auto value = target->dwClassId;
    MonsterStats* stats = sub_0000000140067150(target->tableIndex, value);
    unsigned int flag = stats ? stats->flags & 16 : 0;
    if (!flag)
        return 0;
    if (unit)
        unit->dwFlagEx |= 0x40;
    sub_00000001400B96B0(target, 5, 0);
    return 1;
}
