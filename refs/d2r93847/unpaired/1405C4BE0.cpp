// Runs 0x1405C4C00 for each of the player's pet types (AiThink3.cpp).

struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001404FF990_ForEachPetType(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg1, void* pArg2, bool bFlag);   // 0x00000001404FF990
void sub_00000001405C4C00(D2GameStrc* pGame, D2UnitStrc* pPet, void* pArg);   // 0x00000001405C4C00

// 0x00000001405C4BE0
void sub_00000001405C4BE0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    sub_00000001404FF990_ForEachPetType(pGame, pPlayer, (void*)sub_00000001405C4C00, pArg, false);
}
