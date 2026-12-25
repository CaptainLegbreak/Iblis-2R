struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2UnitStrc
{
    char unk0x000[0x12C];
    int dwOwnerGUID;                          // 0x12C
};
struct Record_1401B7560
{
    char unk0x00[0xA4];
    short aEvents[4];                       // 0xA4
    short aFunctions[4];                    // 0xAC
};

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
void sub_000000014036AFD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10);   // 0x000000014036AFD0

inline int UNITS_GetOwnerId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

// Registers a passive skill's event functions on a unit, under the skill's own id as the state.
// 0x0000000140364C80
int sub_0000000140364C80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pRecord = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pRecord)
        return 0;
    const int nOwnerId = UNITS_GetOwnerId(pUnit);
    sub_000000014036AFD0(pGame, pUnit, nSkillId, nSkillLevel, UNITS_GetOwnerId(pUnit), 0, nSkillId, nullptr, pRecord->aEvents, pRecord->aFunctions, 0);
    return 1;
}
