// The helpers defined inline have no call here: the link inlined them.

struct D2StatListStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    int nState;                             // 0x20
    float fDelay;                     // 0x24
};
struct D2SkillsTxt
{
    char unk0x00[0x80];
    int dwAuraLenCalc;                      // 0x80
};
struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0xCC];
    D2GameStrc* pUnkD8;                      // 0x0D8
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type this unit uses
void Event(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
// iblis: differs the same object under the type this unit uses
D2StatListStrc* AllocState(int nFlags, int nExpireFrame, int nUnitType, unsigned int nUnitGUID);   // 0x0000000140253420
// iblis: differs the same object under the type this unit uses
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the same object under the type this unit uses
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int bType);   // 0x0000000140253E30
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void Gfx(D2UnitStrc* pUnit, int nState);   // 0x000000014029D440
// iblis: differs the same object under the type this unit uses
void sub_0000000140466D20(D2UnitStrc* pUnit, D2StatListStrc* pList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x0000000140466D20
// iblis: differs the same object under the type this unit uses
void sub_000000014028F7C0(D2UnitStrc* pUnit, bool bRefresh);   // 0x000000014028F7C0
// iblis: differs the same object under the type this unit uses
void sub_00000001403640F0(D2GameStrc* pUnkD8, D2UnitStrc* pUnit);   // 0x00000001403640F0
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x00000001403AEE60
// iblis: differs the same object under the type this unit uses

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pList, int nExpireFrame)
{
    if (nExpireFrame > 0)
        pList->dwFlags |= 2;
    pList->fDelay = static_cast<float>(nExpireFrame);
}

inline void SKILLS_RefreshUnit(D2UnitStrc* pUnit)
{
    sub_000000014028F7C0(pUnit, true);
    if (pUnit && pUnit->dwUnitType == 0)
        sub_00000001403640F0(pUnit->pUnkD8, pUnit);
}

// Puts the state on the unit for the skill's aura length, or renews it, and gives it the skill's aura stats.
// 0x0000000140474940
bool sub_0000000140474940(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, int nState, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pUnkD8->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return false;
    int nExpireFrame = sub_00000001402C1610(pUnkD8->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    if (nExpireFrame < 1)
        nExpireFrame = 1;
    nExpireFrame += pUnkD8->frame;
    D2StatListStrc* pList = sub_0000000140254A60(pUnit, nState);
    if (!pList)
    {
        pList = AllocState(2, nExpireFrame, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit));
        if (!pList)
            return false;
        pList->nState = nState;
        sub_0000000140255AD0(pList, SKILLS_RemoveStateAndRefreshPassives);
        Merge(pUnit, pList, 1);
        sub_000000014029D1C0((D2UnitStrc*)pUnit, nState, 1);
    }
    Gfx(pUnit, nState);
    STATLIST_SetExpireFrame(pList, nExpireFrame);
    Event(pUnkD8, pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
    sub_0000000140466D20(pUnit, pList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    SKILLS_RefreshUnit(pUnit);
    return true;
}
