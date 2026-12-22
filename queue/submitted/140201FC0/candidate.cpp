struct D2UnitStrc
{
    char unk0x000[0x12C];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x1BD - 0x130];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_0000000140200DF0(D2UnitStrc* pUnit, int nSkill);   // 0x0000000140200DF0
struct Unit_140076480;
struct Room_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480* pUnit);   // 0x0000000140076480
int sub_00000001402E4EE0(unsigned char nVersion, int nMissile, int nLevel);   // 0x00000001402E4EE0
void sub_00000001401BB980(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMissile, int nUnused, int nSkill, int nLevel, int nOwner, int nVelocity);   // 0x00000001401BB980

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
// 0x0000000140201FC0
int sub_0000000140201FC0(D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    unsigned char nVersion = UNITS_GetVersion(pUnit);
    if (!sub_000000014006CD90(nVersion, nSkill))
        return 0;
    const int nMissile = sub_0000000140200DF0(pUnit, nSkill);
    if (nMissile < 0)
        return 0;
    D2UnitStrc* pTarget = reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(pUnit)));
    if (!pTarget)
        return 0;
    const int nVelocity = sub_00000001402E4EE0(nVersion, nMissile, nLevel);
    sub_00000001401BB980(pUnit, pTarget, nMissile, nVersion, nSkill, nLevel, UNITS_GetOwnerGUID(pUnit), nVelocity);
    return 1;
}
