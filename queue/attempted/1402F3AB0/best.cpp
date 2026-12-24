// Iblis-Codex: PLRMSG_UseSkillOnUnit (Source/D2Game/PLAYER/PlrMsg.cpp).
#include "D2Assert.h"

struct D2GameStrc;
struct Unit;
struct Unit_140255BE0;
struct Target_140313930;
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char aPad02[0x32];
    char nRange;                            // 0x34
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char aPad08[0x28];
    int nTargetGUID;                        // 0x30
};
struct D2PlayerDataStrc
{
    char aPad00[0xF0];
    Target_140313930* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char aPad018[0x98];
    unsigned char nB0;                      // 0x0B0
};
struct Inventory
{
    int signature;                          // 0x00
    char aPad04[0x3C];
    D2UnitStrc* pCursorItem;                // 0x40
};

void* sub_0000000140236970(Unit* pUnitArg);   // 0x0000000140236970
bool sub_000000014023D4E0(D2UnitStrc* pUnit);   // 0x000000014023D4E0
D2SkillStrc* PLRMSG_SelectDualWieldSkill(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x00000001402F2FE0
int sub_00000001402F3490(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc** ppSkill, int* pTargetGUID, int* pUnitType, int nUnused, int* pMode, int* pOut);   // 0x00000001402F3490
D2UnitStrc* sub_000000014032BC80(D2GameStrc* game, int type, int id);   // 0x000000014032BC80
int sub_000000014028F730(Unit* unit);   // 0x000000014028F730
int sub_0000000140255BE0(Unit_140255BE0* pUnit, unsigned int nEntry);   // 0x0000000140255BE0
// iblis: differs the original tests eax after this call, so it returns an int
int sub_000000014023C940(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014023C940
int sub_000000014023C6E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
int StartModeID(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nMode, int nUnitType, int nUnitGUID, int nUnused, int nArg8);   // 0x00000001403398C0
void sub_000000014030FBC0(Target_140313930* target, unsigned char type, int id, unsigned short token, int value);   // 0x000000014030FBC0

inline Unit* Cast(D2UnitStrc* p) { return reinterpret_cast<Unit*>(p); }

// The hand the attack is for: the attack skill's own field, or -1 for any other skill.
__forceinline int SKILLS_GetAttackHand(D2SkillStrc* pSkill)
{
    if (pSkill && pSkill->pSkillsTxt->nSkillId)
        return -1;
    return pSkill->nTargetGUID;
}
__forceinline bool PLRMSG_HasCursorItem(D2UnitStrc* pUnit)
{
    Inventory* const pInventory = static_cast<Inventory*>(sub_0000000140236970(Cast(pUnit)));
    return pInventory && pInventory->signature == 0x1020304 && pInventory->pCursorItem;
}
__forceinline bool PLRMSG_CanAct(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    if (pUnit->dwUnitType == 0)
    {
        if (pUnit->nB0)
            return false;
        if (PLRMSG_HasCursorItem(pUnit))
            return false;
    }
    return pUnit->dwAnimMode != 0 && pUnit->dwAnimMode != 17;
}
__forceinline int SKILLS_GetSkillRange(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (!pSkill || !pSkill->pSkillsTxt)
        return 0;
    int nRange = pSkill->pSkillsTxt->nRange;
    if (nRange == 3)
    {
        nRange = (sub_000000014028F730(Cast(pUnit)) != 0) + 1;
        if (pUnit->dwUnitType == 0 && nRange != 1 && sub_0000000140255BE0(reinterpret_cast<Unit_140255BE0*>(pUnit), 0x27))
            return 1;
    }
    return nRange;
}
__forceinline int PLRMSG_StartSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc*& pSkill, int nUnitType, int nUnitGUID, const int& nArg, int bNoRange)
{
    if (!PLRMSG_CanAct(pUnit))
        return 1;
    int nGUID = nUnitGUID;
    int nType = nUnitType;
    int nUseArg;
    if (sub_000000014023D4E0(pUnit))
    {
        D2SkillStrc* const pOld = pSkill;
        pSkill = PLRMSG_SelectDualWieldSkill(pUnit, pSkill);
        if (pOld != pSkill)
            nUseArg = 0;
        else
            nUseArg = nArg;
    }
    else
    {
        nUseArg = nArg;
    }
    D2SkillStrc* pUseSkill = pSkill;
    int nMode = 0;
    int nResult = sub_00000001402F3490(pGame, pUnit, &pUseSkill, &nGUID, &nType, 0, &nMode, &nUseArg);
    if (nResult)
        return nResult;
    nUnitGUID = nGUID;
    nUnitType = nType;

    D2SkillStrc* const pTheSkill = pUseSkill;
    D2UnitStrc* const pTarget = sub_000000014032BC80(pGame, nUnitType, nUnitGUID);
    if (!bNoRange && pTarget)
    {
        switch (SKILLS_GetSkillRange(pUnit, pTheSkill))
        {
        case 1:
            if (sub_000000014023C6E0(pUnit, pTarget, sub_000000014023C940(pUnit, pTarget), nullptr))
                break;
        case 4:
            nResult = StartModeID(pGame, pUnit, nullptr, 3, nUnitType, nUnitGUID, 0, 0);
            if (!nResult)
                nResult = 4;
            return nResult;
        }
    }
    return StartModeID(pGame, pUnit, pTheSkill, nMode, nUnitType, nUnitGUID, 0, nUseArg);
}

// Uses a skill on a unit, or first runs up to it; tells the client when that can't be done.
// 0x00000001402F3AB0
int sub_00000001402F3AB0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnitType, int nUnitGUID, D2SkillStrc* pSkill, int nArg, int bNoRange)
{
    D2SkillStrc* const pFirst = pSkill;
    const int nHand = SKILLS_GetAttackHand(pFirst);
    const int nResult = PLRMSG_StartSkill(pGame, pUnit, pSkill, nUnitType, nUnitGUID, nArg, bNoRange);
    if (!nResult)
        return 0;
    if (SKILLS_GetAttackHand(pFirst) != nHand)
        PLRMSG_SelectDualWieldSkill(pUnit, pFirst);
    if (nResult != 4 && pUnit && pUnit->dwUnitType == 0 && pUnit->pPlayerData->pClient)
    {
        D2_ASSERT(pSkill);
        sub_000000014030FBC0(pUnit->pPlayerData->pClient, 0, pUnit->dwUnitId, pSkill->pSkillsTxt->nSkillId, 0);
    }
    return nResult;
}
