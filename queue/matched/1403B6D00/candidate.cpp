struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403C9CA0(void* pUnused, D2UnitStrc* pUnit, int nType, int nState);   // 0x00000001403C9CA0
long long sub_00000001403B6C30(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkillId, int nSkillLevel, int nOwnerGuid, int nFunction, int nType, int nState, D2UnitStrc* pOwner);   // 0x00000001403B6C30

// Registers a curse's or aura's up to four event functions on a unit, after taking off those of the same state.
// 0x00000001403B6D00
void sub_00000001403B6D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10)
{
    if (pEvents[0] < 0 || pFunctions[0] <= 0)
        return;
    // The first argument is one that function never uses.
    sub_00000001403C9CA0(pUnit, pUnit, 1, nState);
    for (long long i = 0; i < 4; ++i)
    {
        if (pEvents[i] < 0 && pFunctions[i] <= 0)
            return;
        sub_00000001403B6C30(pGame, pUnit, pEvents[i], nSkillId, nSkillLevel, nOwnerGuid, pFunctions[i], 1, nState, pOwner);
    }
}
