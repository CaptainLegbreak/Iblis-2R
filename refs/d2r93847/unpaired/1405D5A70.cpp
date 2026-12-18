// 0x00000001405D5A70  D2Game\src\Ai\AiPet.cpp
// D2R-only (pets). The unit a pet belongs to: its owner record says whether that is a player (1) or a monster (2),
// and gives its id.

struct D2GameStrc;
struct D2UnitStrc;

int sub_0000000140544A00_GetOwnerKind(D2UnitStrc* pUnit);   // 0x0000000140544A00
int sub_0000000140544A60_GetOwnerId(D2UnitStrc* pUnit);   // 0x0000000140544A60
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80

// 0x00000001405D5A70
D2UnitStrc* sub_00000001405D5A70_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nKind = sub_0000000140544A00_GetOwnerKind(pUnit);
    if (!nKind)
    {
        return nullptr;
    }

    D2UnitStrc* pOwner = nullptr;
    switch (nKind)
    {
    case 1:
        pOwner = SUNIT_GetServerUnit(pGame, 0, sub_0000000140544A60_GetOwnerId(pUnit));
        break;
    case 2:
        pOwner = SUNIT_GetServerUnit(pGame, 1, sub_0000000140544A60_GetOwnerId(pUnit));
        break;
    }
    return pOwner;
}
