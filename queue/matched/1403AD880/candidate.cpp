struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;
void sub_00000001403974C0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage);   // 0x00000001403974C0
// iblis: differs the damage goes along as a fourth argument, which its body hands on unread

struct D2MissileDamageCallback
{
    void* pTable;                           // 0x00
    D2GameStrc* pGame;                      // 0x08
    D2UnitStrc* pMissile;                   // 0x10
    D2DamageStrc* pDamage;                  // 0x18
};

// The callback's call: sets the missile's damage flags for the unit it's given.
// 0x00000001403AD880
void sub_00000001403AD880(D2MissileDamageCallback* pThis, D2UnitStrc* const* ppTarget)
{
    sub_00000001403974C0(pThis->pGame, pThis->pMissile, *ppTarget, pThis->pDamage);
}
