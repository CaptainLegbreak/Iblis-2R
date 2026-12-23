struct D2Object14033AA30Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2GameStrc;
struct D2UnitStrc;
void Kill(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill);   // 0x0000000140399A60

// 0x000000014033AA30
void sub_000000014033AA30(D2Object14033AA30Strc* pObject, void** ppValue)
{
    Kill((D2GameStrc*)pObject->p8, (D2UnitStrc*)(*ppValue), 0, 1);
}
