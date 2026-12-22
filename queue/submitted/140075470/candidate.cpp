struct D2UnitStrc {
    unsigned int dwUnitType;
    unsigned int dwClassId;
    unsigned char reserved[284];
    unsigned int dwFlagEx;
    unsigned int secondaryFlags;
    unsigned char padding[145];
    unsigned char tableIndex;
};
int sub_0000000140294290(void*, int); // 0x140294290
// iblis: differs this unit's own view of the types; same registers and sizes

struct MonsterStats {
    unsigned char reserved[5];
    unsigned char flags;
};
MonsterStats* sub_000000014006CB50(unsigned char, int); // 0x14006CB50

// 0x140075470
int sub_0000000140075470(void* unused, D2UnitStrc* target)
{
    if (!sub_0000000140294290(target, 0) || !target || target->dwUnitType != 1)
        return 0;
    MonsterStats* stats = sub_000000014006CB50(target->tableIndex, target->dwClassId);
    int flag = stats ? stats->flags & 16 : 0;
    if (!flag)
        return 0;
    return 1;
}
