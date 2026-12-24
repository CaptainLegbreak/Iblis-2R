struct D2UnitStrc {
    unsigned int dwUnitType;
    unsigned int dwClassId;
    unsigned char reserved[284];
    unsigned int dwFlagEx;
    unsigned int secondaryFlags;
    unsigned char padding[145];
    unsigned char tableIndex;
};
int sub_000000014024D2D0(void*, int); // 0x14024D2D0
// iblis: differs this unit's own view of the types; same registers and sizes

struct MonsterStats {
    unsigned char reserved[5];
    unsigned char flags;
};
MonsterStats* sub_0000000140067150(unsigned char, int); // 0x140067150

// 0x14006B960
int sub_000000014006B960(void* unused, D2UnitStrc* target)
{
    if (!sub_000000014024D2D0(target, 0) || !target || target->dwUnitType != 1)
        return 0;
    MonsterStats* stats = sub_0000000140067150(target->tableIndex, target->dwClassId);
    int flag = stats ? stats->flags & 16 : 0;
    if (!flag)
        return 0;
    return 1;
}
