#include "D2Assert.h"

struct D2GameStrc;
struct D2SkillsTxt_1402F3250
{
    short nSkillId;                         // 0x00
    char p02[0x25];
    unsigned char nFlags27;                 // 0x27
};
struct D2SkillStrc_1402F3250
{
    D2SkillsTxt_1402F3250* pSkillsTxt;      // 0x00
    D2SkillStrc_1402F3250* pNextSkill;      // 0x08
    int nMode;                              // 0x10
    char p14[0x1C];
    int n30;                                // 0x30
    char p34[0x18];
    int nOwnerGUID;                         // 0x4C
};
struct Target_140313930
{
    int nId;                                // 0x00
    int nState;                             // 0x04
};
struct D2PlayerDataStrc_1402F3250
{
    char p00[0xF0];
    Target_140313930* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc_1402F3250* pPlayerData;  // 0x010
    char p018[0x98];
    unsigned char nField0xB0;               // 0x0B0
};
struct D2InventoryStrc_1402F3250
{
    int dwSignature;                        // 0x00
    char p04[0x3C];
    D2UnitStrc* pCursorItem;                // 0x40
};
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
bool sub_000000014023D4E0(D2UnitStrc* pUnit);   // 0x000000014023D4E0
D2SkillStrc_1402F3250* PLRMSG_SelectDualWieldSkill(D2UnitStrc* pUnit, D2SkillStrc_1402F3250* pSkill);   // 0x00000001402F2FE0
int sub_00000001402F3250(D2UnitStrc* pUnit, D2SkillStrc_1402F3250** ppSkill, int nX, int nY, int* pMode, int* pOnHand);   // 0x00000001402F3250
int sub_0000000140339700(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc_1402F3250* pSkill, int nMode, int nX, int nY, int nFlags, int nOnHand);   // 0x0000000140339700
void sub_000000014030FBC0(Target_140313930* target, unsigned char type, int id, unsigned short token, int value);   // 0x000000014030FBC0

inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc_1402F3250* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
// Whether a player's hands are free to use a skill, and the unit is alive.
inline int UNITS_CanUseSkill(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 0)
    {
        if (pUnit->nField0xB0)
            return 0;
        if (INVENTORY_GetCursorItem(static_cast<D2InventoryStrc_1402F3250*>(sub_0000000140236970(pUnit))))
            return 0;
    }
    if (pUnit->mode == 0 || pUnit->mode == 17)
        return 0;
    return 1;
}
inline int SKILLS_GetSkillId(D2SkillStrc_1402F3250* pSkill) { return pSkill ? pSkill->pSkillsTxt->nSkillId : 0; }
// The hand that the plain attack uses; other skills have none.
inline int GetAttackHand(D2SkillStrc_1402F3250* pSkill)
{
    if (SKILLS_GetSkillId(pSkill) == 0)
        return pSkill->n30;
    return -1;
}
inline Target_140313930* SUNIT_GetClientFromPlayer(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline int UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, int& nOnHand, D2SkillStrc_1402F3250*& pSkill)
{
    if (!pUnit || !UNITS_CanUseSkill(pUnit))
        return 1;
    if (sub_000000014023D4E0(pUnit))
    {
        D2SkillStrc_1402F3250* const pOld = pSkill;
        pSkill = PLRMSG_SelectDualWieldSkill(pUnit, pSkill);
        if (pOld != pSkill)
        {
            *(volatile int*)&nOnHand = 0;
        }
    }
     D2SkillStrc_1402F3250* pUsed = pSkill;
    int nMode = 0;
    int nResult = sub_00000001402F3250(pUnit, &pUsed, nX, nY, &nMode, &nOnHand);
    if (nResult == 0)
        nResult = sub_0000000140339700(pGame, pUnit, pUsed, nMode, nX, nY, nResult, nOnHand);
    return nResult;
}

// Lets a player use a skill at a place; when it can't be used, puts the hands back and tells the client.
// 0x00000001402F3750
int sub_00000001402F3750(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, int nOnHand, D2SkillStrc_1402F3250* pSkill)
{
    D2SkillStrc_1402F3250* const pAsked = pSkill;
    const int nHand = GetAttackHand(pAsked);
    const int nResult = UseSkill(pGame, pUnit, nX, nY, nOnHand, pSkill);
    if (nResult != 0)
    {
        if (GetAttackHand(pAsked) != nHand)
            PLRMSG_SelectDualWieldSkill(pUnit, pAsked);
        if (nResult != 4)
        {
            Target_140313930* const pClient = SUNIT_GetClientFromPlayer(pUnit);
            if (pClient)
            {
                D2_ASSERT(pSkill);
                sub_000000014030FBC0(pClient, 0, pUnit->id, pSkill->pSkillsTxt->nSkillId, 0);
            }
        }
    }
    return nResult;
}
