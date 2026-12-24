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

// 0x14017D8A0
int sub_000000014017D8A0(D2UnitStrc* unit)
{
    if (!((D2UnitStrc*)sub_000000014006C8A0((Unit_14006C8A0*)unit)))
        return 0;
    if (unit)
        unit->secondaryFlags &= ~0x40000u;
    return 1;
}
