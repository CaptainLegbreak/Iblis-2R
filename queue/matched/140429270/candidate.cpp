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

const D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
// iblis: differs the same object under the type this unit uses
void EVENT_ScheduleTimer(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
D2StatListStrc* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same object under the type this unit uses
D2StatListStrc* AllocState(int nFlags, int nExpireFrame, int nUnitType, unsigned int nUnitGUID);   // 0x000000014020D7D0
// iblis: differs the same object under the type this unit uses
struct StatListCallback_140255AD0
{
    char unk0x00[0x80];
    void* pfnOnRemove;                      // 0x80
};
template<class List, class Callback>
inline void STATLIST_SetRemoveCallback(List* pList, Callback pfnRemove)
{
    reinterpret_cast<StatListCallback_140255AD0*>(pList)->pfnOnRemove = reinterpret_cast<void*>(pfnRemove);
}
// iblis: differs the same object under the type this unit uses
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int bType);   // 0x000000014020DFF0
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void Gfx(D2UnitStrc* pUnit, int nState);   // 0x0000000140255720
// iblis: differs the same object under the type this unit uses
void sub_000000014041B5C0(D2UnitStrc* pUnit, D2StatListStrc* pList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0
// iblis: differs the same object under the type this unit uses
void sub_00000001402487B0(D2UnitStrc* pUnit, bool bRefresh);   // 0x00000001402487B0
// iblis: differs the same object under the type this unit uses
void sub_0000000140318D70(D2GameStrc* pUnkD8, D2UnitStrc* pUnit);   // 0x0000000140318D70
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140363150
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
    sub_00000001402487B0(pUnit, true);
    if (pUnit && pUnit->dwUnitType == 0)
        sub_0000000140318D70(pUnit->pUnkD8, pUnit);
}

// Puts the state on the unit for the skill's aura length, or renews it, and gives it the skill's aura stats.
// 0x0000000140429270
bool sub_0000000140429270(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, int nState, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pUnkD8->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return false;
    int nExpireFrame = sub_000000014028D240(pUnkD8->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    if (nExpireFrame < 1)
        nExpireFrame = 1;
    nExpireFrame += pUnkD8->frame;
    D2StatListStrc* pList = sub_000000014020EC20(pUnit, nState);
    if (!pList)
    {
        pList = AllocState(2, nExpireFrame, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit));
        if (!pList)
            return false;
        pList->nState = nState;
        STATLIST_SetRemoveCallback(pList, SKILLS_RemoveStateAndRefreshPassives);
        Merge(pUnit, pList, 1);
        sub_00000001402554A0((D2UnitStrc*)pUnit, nState, 1);
    }
    Gfx(pUnit, nState);
    STATLIST_SetExpireFrame(pList, nExpireFrame);
    EVENT_ScheduleTimer(pUnkD8, pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
    sub_000000014041B5C0(pUnit, pList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    SKILLS_RefreshUnit(pUnit);
    return true;
}
