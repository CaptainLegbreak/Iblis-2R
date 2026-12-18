// 0x00000001404A6900  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): the nearest player target around a unit (0x140596340 over the units nearby with the
// 0x1404A8930 test, mode 2): none without a room, the unit itself when nothing qualifies; a target closer than 4
// sets the flag.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct AiTacticsTargetSearch
{
    D2UnitStrc* pTarget;                             // +0x00
    char _unk0x08[0x10];
    int nDistance;                                   // +0x18
    char _unk0x1C[0x70 - 0x1C];
};

typedef int (*AITARGETTEST)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, AiTacticsTargetSearch* pSearch);

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_0000000140596340(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTacticsTargetSearch* pSearch, AITARGETTEST pfTest, int nMode);   // 0x0000000140596340
int sub_00000001404A8930(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, AiTacticsTargetSearch* pSearch);   // 0x00000001404A8930

// 0x00000001404A6900
D2UnitStrc* sub_00000001404A6900(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pbClose)
{
    if (!UNITS_GetRoom(pUnit))
    {
        return nullptr;
    }

    AiTacticsTargetSearch tSearch;
    tSearch.pTarget = nullptr;
    tSearch.nDistance = 0x7FFFFFFF;
    sub_0000000140596340(pGame, pUnit, &tSearch, sub_00000001404A8930, 2);
    if (!tSearch.pTarget)
    {
        return pUnit;
    }

    if (tSearch.nDistance < 4)
    {
        *pbClose = 1;
    }

    return tSearch.pTarget;
}
