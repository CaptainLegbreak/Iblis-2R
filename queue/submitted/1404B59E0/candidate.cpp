// Orders a unit to walk to a point: when the point is valid for it, marks the monster's AI state 7, starts the move
// (0x14042CA70) and records the target and the command kinds on its AI command 4.
#include "D2Assert.h"
struct D2GameStrc;
struct Ai_1404B59E0
{
    char unk0x00[0x20];
    int nState;                             // 0x20
};
struct D2MonsterDataStrc_1404B59E0
{
    char unk0x00[0x40];
    Ai_1404B59E0* pAi;                      // 0x40
};
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    char unk0x08[0x10 - 0x08];
    D2MonsterDataStrc_1404B59E0* pMonsterData;   // 0x10
};
struct Point_1404B59E0
{
    int n00;                                // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
};
struct AiCommand
{
    unsigned char reserved[20];
    int x, y;
    int nKind;                              // 0x1C
    int nNext;                              // 0x20
};
unsigned int sub_0000000140413400(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413400
void sub_000000014042CA70(D2GameStrc* game, D2UnitStrc* unit, int x, int y);   // 0x000000014042CA70
AiCommand* sub_0000000140339B40(D2GameStrc*, D2UnitStrc*, int);   // 0x0000000140339B40

static inline Ai_1404B59E0* MonsterAi_1404B59E0(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc_1404B59E0* pData = pUnit->pMonsterData;
    return pData ? pData->pAi : nullptr;
}

// 0x00000001404B59E0
bool sub_00000001404B59E0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, Point_1404B59E0* pPoint)
{
    if (!pUnit || !pPoint || !pPoint->nX || !pPoint->nY)
        return false;
    if (!sub_0000000140413400(pUnit, pPoint->nX, pPoint->nY))
        return false;
    MonsterAi_1404B59E0(pUnit)->nState = 7;
    sub_000000014042CA70(pGame, pUnit, pPoint->nX, pPoint->nY);
    AiCommand* pCommand = sub_0000000140339B40(pGame, pUnit, 4);
    if (pCommand)
    {
        pCommand->x = pPoint->nX;
        pCommand->y = pPoint->nY;
        pCommand->nKind = 12;
        pCommand->nNext = 10;
    }
    return true;
}
