// Accessor shape read from the disassembly.

struct D2GameStrc;
struct D2UnitStrc;
struct AiPetTargetSearch;
void sub_00000001404B9AE0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiPetTargetSearch* pSearch);   // 0x00000001404B9AE0

// 0x00000001404B9AD0
void sub_00000001404B9AD0(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_00000001404B9AE0((D2GameStrc*)pArg0, (D2UnitStrc*)pArg2, (AiPetTargetSearch*)pArg3);
}
