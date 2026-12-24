// Accessor shape read from the disassembly.

struct D2GameStrc;
struct D2UnitStrc;
struct AiPetTargetSearch;
void sub_000000014046DD80(D2GameStrc* pGame, D2UnitStrc* pUnit, AiPetTargetSearch* pSearch);   // 0x000000014046DD80

// 0x000000014046DD70
void sub_000000014046DD70(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_000000014046DD80((D2GameStrc*)pArg0, (D2UnitStrc*)pArg2, (AiPetTargetSearch*)pArg3);
}
