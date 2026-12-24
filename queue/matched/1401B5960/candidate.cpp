struct D2UnitStrc
{
    char unk0x000[0x12C];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x1BD - 0x130];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
int sub_00000001401B4790(D2UnitStrc* pUnit, int nSkill);   // 0x00000001401B4790
struct Unit_14006C8A0;
struct Room_14006C8A0;
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit);   // 0x000000014006C8A0
int sub_000000014029AF70(unsigned char nVersion, int nMissile, int nLevel);   // 0x000000014029AF70
void sub_0000000140184560(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMissile, int nUnused, int nSkill, int nLevel, int nOwner, int nVelocity);   // 0x0000000140184560

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

// Fires the skill's missile at the unit's target, with the missile's velocity for the level.
// 0x00000001401B5960
int sub_00000001401B5960(D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    unsigned char nVersion = UNITS_GetVersion(pUnit);
    if (!sub_0000000140067390(nVersion, nSkill))
        return 0;
    const int nMissile = sub_00000001401B4790(pUnit, nSkill);
    if (nMissile < 0)
        return 0;
    D2UnitStrc* pTarget = reinterpret_cast<D2UnitStrc*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(pUnit)));
    if (!pTarget)
        return 0;
    const int nVelocity = sub_000000014029AF70(nVersion, nMissile, nLevel);
    sub_0000000140184560(pUnit, pTarget, nMissile, nVersion, nSkill, nLevel, UNITS_GetOwnerGUID(pUnit), nVelocity);
    return 1;
}
