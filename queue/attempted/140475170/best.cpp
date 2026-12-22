// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;

struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x4];
    int nFlags;                             // 0x14
    char unk0x18[0x20];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nVariant;                           // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0xF4];
    D2SkillListStrc* pHolder;               // 0x100
    char unk0x108[0x24];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

struct D2DataTablesStrc
{
    char unk0x00[0x1160];
    int nMissileCount;                      // 0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

int sub_0000000140473C20(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140473C20
D2UnitStrc* sub_0000000140474290(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140474290
int sub_0000000140473240(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140473240
// iblis: differs the same object under the type this unit uses
int sub_0000000140474AE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140474AE0
int sub_00000001404495E0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001404495E0
void sub_00000001403B4880(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMissileId, int nSkillId, int nSkillLevel, int nCastId, int nFlags);   // 0x00000001403B4880
void sub_0000000140379390(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140379390
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromUnitAndId(D2UnitStrc* pUnit, int nSkillId, int nVariant)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pHolder)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pHolder->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    do
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nVariant == nVariant)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
        pSkill = pSkill->pNextSkill;
    } while (pSkill);
    return pBest;
}

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (pUnit)
    {
        UnitEvent* pNext;
        for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
        {
            pNext = pEvent->next;
            if (pEvent->type == nType)
                sub_0000000140335020(pGame, pEvent);
        }
    }
}

// Leap Attack: ends the leap on its landing frame and looks for something to hit, sets the leap's speed at its start,
// and deals the damage in the attack's own frame.
// 0x0000000140475170
int SKILLS_SrvDo078_LeapAttack(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, nSkillId, 0);
    if (!pSkill)
        return 0;
    const int nSkillFlags = pSkill->nFlags;
    if (nSkillFlags & 0x100)
    {
        if (sub_0000000140473C20(pGame, pUnit, pSkill))
        {
            if (pUnit->dwUnitType == 0)
            {
                const int nMissileId = sub_00000001404495E0(pUnit, nSkillId);
                if (nMissileId >= 0 && nMissileId < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissileCount)
                    sub_00000001403B4880(pGame, pUnit, pUnit, nMissileId, nSkillId, nSkillLevel, pUnit->dwOwnerGUID, 0);
            }
            if (!sub_0000000140474290(pGame, pUnit, pSkill))
            {
                EVENT_DeleteEvent(pGame, pUnit, 1);
                Event(pGame, pUnit, 1, pGame->frame + 4, nullptr, 0, 0, 0);
                return 0;
            }
            sub_0000000140379390(pGame, pUnit, 16);
        }
        return 1;
    }
    if (nSkillFlags & 0x80)
        return sub_0000000140473240(pGame, pUnit, pSkill);
    if (nSkillFlags & 0x200)
        return sub_0000000140474AE0(pGame, pUnit, nSkillId, nSkillLevel);
    pSkill->nFlags = 0x1000;
    return 1;
}
