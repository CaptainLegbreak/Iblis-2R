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
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit);   // 0x000000014006C8A0
int sub_000000014024D2D0(D2UnitStrc* pUnit,int includeDead);   // 0x000000014024D2D0

struct MonsterStats {
    unsigned char reserved[5];
    unsigned char flags;
};
MonsterStats* sub_0000000140067150(unsigned char, int); // 0x140067150

// 0x14018D350
int sub_000000014018D350(D2UnitStrc* unit)
{
    D2UnitStrc* target = ((D2UnitStrc*)sub_000000014006C8A0((Unit_14006C8A0*)unit));
    if (!target || !sub_000000014024D2D0((D2UnitStrc*)target, 0) || target->dwUnitType != 1)
        return 0;
    MonsterStats* stats = sub_0000000140067150(target->tableIndex, target->dwClassId);
    int flag = stats ? stats->flags & 16 : 0;
    if (!flag)
        return 0;
    return 1;
}
