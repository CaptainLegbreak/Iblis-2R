#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char unk0x02[0x22];
    unsigned char nFlags[8];                // 0x24
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11B8];
    int nRecords_11E8;                      // 0x11B8: how many skills there are
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
// Something a pet can do.
struct PetAction_140470C20
{
    D2UnitStrc* pTarget;                    // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    int nWeight;                            // 0x10
    int nSkillId;                           // 0x14
    char unk0x18[4];
    int nMode;                              // 0x1C
    int nRepeats;                           // 0x20
    unsigned char nKind;                    // 0x24
    bool bPlainMode;                        // 0x25
};
struct PetState_140470C20
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
    char unk0x16[0x50 - 0x16];
    D2UnitStrc* pTarget;                    // 0x50
    int nLastSkill;                         // 0x58
    int nRepeats;                           // 0x5C
};
struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void D2GAME_AssignSkill(D2UnitStrc* pUnit, int nHand, int nSkillId, unsigned int nOwnerGUID);   // 0x0000000140368060
int sub_000000014046DAE0(D2GameStrc* pGame, D2UnitStrc* pUnit, PetState_140470C20* pState, PetAction_140470C20* pAction);   // 0x000000014046DAE0
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x000000014038CB80
int D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x000000014038C4A0
// iblis: differs it returns whether the mode changed, which most callers leave unread
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
// iblis: differs a record of the skills table, under the name this unit uses
int SUNIT_AreUnitsHostile(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned char bFlag);   // 0x000000014032E420
// iblis: differs the game under the name this unit uses, and the flag as a byte

inline int AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, &tModeChange);
    tModeChange.target = pTarget;
    return D2GAME_ModeChange(pGame, &tModeChange, 1);
}
inline int AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, &tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    return D2GAME_ModeChange(pGame, &tModeChange, 1);
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Has a pet do one of the things it can, and notes what it did last and how often in a row.
// 0x0000000140470C20
bool RunAction(D2GameStrc* pGame, D2UnitStrc* pUnit, PetState_140470C20* pState, PetAction_140470C20* pLast, PetAction_140470C20* pAction)
{
    bool bDone = false;
    bool bNote = false;
    D2SkillsTxt* pSkillsTxt = nullptr;
    if (pAction->nKind == 6)
    {
        D2GAME_AssignSkill(pUnit, 0, pAction->nSkillId, -1);
    }
    else
    {
        const int nCheck = sub_000000014046DAE0(pGame, pUnit, pState, pAction);
        if (nCheck == 0)
        {
            bDone = true;
            bNote = true;
        }
        else if (nCheck == 1)
        {
            if (!pAction->bPlainMode)
                bDone = AITACTICS_UseSkill(pGame, pUnit, pAction->nMode, pAction->nSkillId, pAction->pTarget, pAction->nX, pAction->nY, 1) != 0;
            else if (pAction->nX > 0 || pAction->nY > 0)
                bDone = AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, pAction->nMode, pAction->nX, pAction->nY) != 0;
            else
                bDone = AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, pAction->nMode, pAction->pTarget) != 0;
            pSkillsTxt = pAction->bPlainMode ? nullptr : sub_0000000140067390(pGame->nVersion, pAction->nSkillId);
        }
    }
    if (!bDone)
        return false;
    if (pSkillsTxt && (pSkillsTxt->nFlags[1] & 8))
        bNote = true;
    if (pAction->pTarget && SUNIT_AreUnitsHostile(pGame, pUnit, pAction->pTarget, 1) && !(pAction->nKind == 2 && (pState->nFlags & 2)))
        pState->pTarget = pAction->pTarget;
    if (bNote)
    {
        pState->nRepeats = pLast == pAction ? pLast->nRepeats + 1 : 0;
        pState->nLastSkill = pAction->bPlainMode ? DATATBLS_GetDataTables(pGame->nVersion)->nRecords_11E8 : pAction->nSkillId;
    }
    return true;
}
