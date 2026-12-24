struct D2Object1402EFE00Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2GameStrc;
struct D2UnitStrc;
void Kill(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill);   // 0x000000014034E540

// 0x00000001402EFE00
void sub_00000001402EFE00(D2Object1402EFE00Strc* pObject, void** ppValue)
{
    Kill((D2GameStrc*)pObject->p8, (D2UnitStrc*)(*ppValue), 0, 1);
}
