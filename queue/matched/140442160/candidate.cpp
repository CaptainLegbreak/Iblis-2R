#include "D2Assert.h"
struct D2GameStrc;
struct AiCommand_140442160
{
    char pad000[0x20];
    int nParam;                             // 0x20
    char pad024[4];
    unsigned char nKind;                    // 0x28
};
struct MonsterData_140442160
{
    char pad000[0x38];
    AiCommand_140442160* pAi;                    // 0x38
};
struct Path
{
    char pad000[0xBF];
    unsigned char fieldBF;                  // 0xBF
};
struct D2UnitStrc
{
    int type;                               // 0x00
    char pad004[0x10 - 0x04];
    MonsterData_140442160* pMonsterData;         // 0x10
    char pad018[0x38 - 0x18];
    Path* path;                             // 0x38
};
struct SlotState_14038CB80{int nSlot,nValue;D2UnitStrc* pUnit;D2UnitStrc* pTarget;void* payload;unsigned long long state20,state28;};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, SlotState_14038CB80* pChange, int nFlag);   // 0x000000014038C4A0

inline AiCommand_140442160* GetAi_140442160(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->type == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAi;
    return nullptr;
}
inline void SetSteps_140442160(D2UnitStrc* pUnit, unsigned char nSteps)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type != 5);
    if (pUnit->path)
        pUnit->path->fieldBF = nSteps;
}

// Sends the monster walking to its target and remembers how it should walk.
// 0x0000000140442160
void sub_0000000140442160(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int, int nParam)
{
    if (nParam == 1)
        nParam = 7;
    AiCommand_140442160* pAi = GetAi_140442160(pUnit);
    if (nParam)
        pAi->nParam = nParam;
    pAi->nKind = 4;
    SlotState_14038CB80 tState;
    sub_000000014038CB80(pUnit, 2, &tState);
    SetSteps_140442160(pUnit, 0);
    tState.pTarget = pTarget;
    D2GAME_ModeChange(pGame, &tState, 1);
}
