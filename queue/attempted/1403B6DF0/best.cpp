// The helpers defined inline have no call here: the link inlined them.

struct D2GameStrc;
struct D2UnitStrc;

struct D2SkillEventNodeStrc
{
    char unk0x00[0x4];
    int nType;                              // 0x04
    int nSkillLevel;                        // 0x08
    int nSkillId;                           // 0x0C
    char unk0x10[0x20];
    D2SkillEventNodeStrc* pNext;            // 0x30
};

struct D2UnitStrc
{
    char unk0x00[0xE0];
    D2SkillEventNodeStrc* pSkillEvents;     // 0xE0
};

struct UnitRef
{
    int nUnitType;                          // 0x00
    int nUnitGUID;                          // 0x04

    UnitRef(int nType, int nGUID) : nUnitType(nType), nUnitGUID(nGUID) {}
    ~UnitRef() {}
};

struct Object;
struct Event_1403C9BB0;
struct D2DamageStrc;
typedef int (*SkillEventFunction)(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel, int nArg8, UnitRef tTarget);
extern SkillEventFunction const g_000000014164C5B0[];   // 0x000000014164C5B0
Event_1403C9BB0* sub_00000001403C9BB0(void* pGame, Object* pObject, int nType, int nIndex, int nA, int nB, void* pContext, int nX, int nY, UnitRef* pUnit);   // 0x00000001403C9BB0

inline bool SKILLS_HasEventSet(D2UnitStrc* pUnit, int nType, int nSkillId, int nSkillLevel)
{
    if (pUnit)
    {
        D2SkillEventNodeStrc* pNext;
        for (D2SkillEventNodeStrc* pNode = pUnit->pSkillEvents; pNode; pNode = pNext)
        {
            pNext = pNode->pNext;
            if (pNode->nType == nType && pNode->nSkillLevel == nSkillLevel && pNode->nSkillId == nSkillId)
                return true;
        }
    }
    return false;
}

inline void SKILLS_AddEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, short nFunction, int nSkillId, int nSkillLevel)
{
    if (static_cast<unsigned short>(nFunction) > 40)
        return;
    SkillEventFunction pfFunction = g_000000014164C5B0[nFunction];
    if (!pfFunction)
        return;
    if (nEvent == 14)
    {
        const UnitRef tNone(6, -1);
        pfFunction(pGame, nEvent, pUnit, nullptr, nullptr, nSkillId, 0, 0, tNone);
    }
    else
        sub_00000001403C9BB0(pGame, reinterpret_cast<Object*>(pUnit), nEvent, nSkillId, 0, 0, pfFunction, 2, nSkillLevel, nullptr);
}

// Registers the skill's two aura events on the unit, unless the skill has them there already.
// 0x00000001403B6DF0
void SKILLS_AddAuraEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nUnused, int nSkillLevel, const short* pEvents, const short* pFunctions)
{
    if (SKILLS_HasEventSet(pUnit, 2, nSkillId, nSkillLevel))
        return;
    for (int i = 0; i < 2; ++i)
    {
        if (pEvents[i] >= 0 && pFunctions[i] > 0)
            SKILLS_AddEvent(pGame, pUnit, pEvents[i], pFunctions[i], nSkillId, nSkillLevel);
    }
}
