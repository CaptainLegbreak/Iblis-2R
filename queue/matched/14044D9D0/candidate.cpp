struct D2AiControlStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x4];
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0xF4];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct StatList;
// what the skill hands to its area callback
struct AuraStats
{
    int nSkillId;                           // 0x00
    int nSkillLevel;                        // 0x04
    int nLength;                            // 0x08
    int state;                             // 0x0C
    int nStat;                              // 0x10
    int aStat[5];                           // 0x14
    int nValue;                             // 0x28
    int aValue[5];                          // 0x2C
};
struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pOwner;                      // 0x08
    char unk0x10[0x8];
    AuraStats* pArgs;                       // 0x18
};
struct Curse
{
    D2UnitStrc* caster;                    // 0x00
    D2UnitStrc* target;                    // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    int nLength;                            // 0x18
    int nStat;                              // 0x1C
    int nValue;                             // 0x20
    int state;                             // 0x24
    void* remove;                       // 0x28
};

int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
struct Event_1403EACC0;
void ApplyState(Event_1403EACC0* pEvent);   // 0x00000001403AEF40
bool sub_0000000140284120(D2UnitStrc* pOwner, bool bArg2, bool bArg3, bool bArg4, bool bArg5);   // 0x0000000140284120
struct Game_14049DED0;
struct Unit_14049DED0;
struct AiData_14049DED0;
struct D2UnitStrc;
typedef bool (*AiCondition)(D2UnitStrc* pUnit, int nState);
struct D2UnitStrc;
typedef bool (*AiCondition)(D2UnitStrc* pUnit, int nState);
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nState);   // 0x0000000140441530
void sub_000000014045A8C0();   // 0x000000014045A8C0

// The tree declares ApplyState as void; this caller uses the state list it returns.
inline StatList* SKILLS_ApplyState(Curse* pCurse)
{
    typedef StatList* (*Function)(Event_1403EACC0*);
    return reinterpret_cast<Function>(ApplyState)(reinterpret_cast<Event_1403EACC0*>(pCurse));
}

inline int UNITS_IsDead(D2UnitStrc* pOwner)
{
    if (!pOwner || pOwner->dwFlags & 0x10000)
        return 1;
    switch (pOwner->dwUnitType)
    {
    case 0:
        return pOwner->mode == 0 || pOwner->mode == 17;
    case 1:
        return pOwner->mode == 0 || pOwner->mode == 12;
    default:
        if (pOwner->secondaryFlags & 0x4000000)
            return 1;
        return 0;
    }
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pOwner)
{
    if (pOwner && pOwner->dwUnitType == 1 && pOwner->pMonsterData)
        return pOwner->pMonsterData->pAiControl;
    return nullptr;
}

// Area callback: puts the skill's state with its stats on the target, and makes a monster that can be moved think again.
// 0x000000014044D9D0
int sub_000000014044D9D0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* target)
{
    AuraStats* pArgs = pAuraCallback->pArgs;
    if (!(UNITS_IsDead(target))) { 
    Curse tCurse;
    tCurse.caster = pAuraCallback->pOwner;
    const int nStat = pArgs->nStat;
    tCurse.nSkillId = pArgs->nSkillId;
    tCurse.nSkillLevel = pArgs->nSkillLevel;
    tCurse.nLength = pArgs->nLength;
    tCurse.target = target;
    tCurse.nStat = nStat > 0 ? nStat : -1;
    tCurse.nValue = pArgs->nValue;
    tCurse.state = pArgs->state;
    tCurse.remove = reinterpret_cast<void*>(sub_000000014045A8C0);
    const unsigned char nVersion = pAuraCallback->pGame->nItemsTxtVersion;
    StatList* pStatList = SKILLS_ApplyState(&tCurse);
    if (!pStatList)
        return 0;
    for (int i = 0; i < 5; ++i)
    {
        if (pArgs->aStat[i] >= 0)
            STATLIST_SetStatValue(nVersion, pStatList, pArgs->aStat[i], pArgs->aValue[i], 0);
    }
    if (target->dwUnitType == 1 && sub_0000000140284120(target, true, true, true, true))
        sub_0000000140441530((D2GameStrc*)(reinterpret_cast<Game_14049DED0*>(pAuraCallback->pGame)), (D2UnitStrc*)(reinterpret_cast<Unit_14049DED0*>(target)), (D2AiControlStrc*)(reinterpret_cast<AiData_14049DED0*>(AIGENERAL_GetAiControlFromUnit(target))), 10);
    return 1; } return 0;
}
