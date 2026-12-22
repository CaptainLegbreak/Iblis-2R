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
Room_140076480* sub_0000000140076480(Unit_140076480* pUnit);   // 0x0000000140076480
int sub_0000000140294290(D2UnitStrc* pUnit,int includeDead);   // 0x0000000140294290

struct MonsterStats {
    unsigned char reserved[5];
    unsigned char flags;
};
MonsterStats* sub_000000014006CB50(unsigned char, int); // 0x14006CB50

// 0x1401CF7C0
int sub_00000001401CF7C0(D2UnitStrc* unit)
{
    D2UnitStrc* target = ((D2UnitStrc*)sub_0000000140076480((Unit_140076480*)unit));
    if (!target || !sub_0000000140294290((D2UnitStrc*)target, 0) || target->dwUnitType != 1)
        return 0;
    MonsterStats* stats = sub_000000014006CB50(target->tableIndex, target->dwClassId);
    int flag = stats ? stats->flags & 16 : 0;
    if (!flag)
        return 0;
    return 1;
}
