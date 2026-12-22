struct D2UnitStrc {
    unsigned int dwUnitType;
    unsigned int dwClassId;
    unsigned char reserved[284];
    unsigned int dwFlagEx;
    unsigned int secondaryFlags;
    unsigned char padding[145];
    unsigned char tableIndex;
};
struct Room_140076480;
struct Unit_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480* pUnit); // 0x140076480
void sub_00000001400D0DB0(D2UnitStrc*, int, int); // 0x1400D0DB0

struct MonsterStats {
    unsigned char reserved[5];
    unsigned char flags;
};
MonsterStats* sub_000000014006CB50(unsigned char, int); // 0x14006CB50

// 0x1401CFE60
int sub_00000001401CFE60(D2UnitStrc* unit)
{
    D2UnitStrc* target = (D2UnitStrc*)sub_0000000140076480((Unit_140076480*)unit);
    if (!target || target->dwUnitType != 1)
        return 0;
    auto value = target->dwClassId;
    MonsterStats* stats = sub_000000014006CB50(target->tableIndex, value);
    unsigned int flag = stats ? stats->flags & 16 : 0;
    if (!flag)
        return 0;
    if (unit)
        unit->dwFlagEx |= 0x40;
    sub_00000001400D0DB0(target, 5, 0);
    return 1;
}
