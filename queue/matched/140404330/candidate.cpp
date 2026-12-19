// Ported from D2R 93847 0x0000000140464610 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// 0x0000000140404330  Source/D2Game/Missiles/MissMode.cpp
// D2R unit-iteration callback: hits each unit with a copy of the damage record held in the callback's arguments
// (game and attacker beside it). Built on the verified MindBlast aura callback 0x14056E590.
struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;
struct DamageCallbackStorage;
struct DamageAllocator;

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged); // 0x000000014005F1C0
void sub_00000001403991D0(D2DamageStrc* pDestination, const D2DamageStrc* pSource); // 0x00000001403991D0
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage); // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage); // 0x000000014039A0C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    unsigned __int64 nTaggedObject;
    char aInlineData[0x20];

    __forceinline DamageCallbackObject* getObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (DamageCallbackObject* pObject = getObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct DamageList
{
    void* pData;
    unsigned __int64 nSize;
    __int64 nCapacity;

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    char aDamage[0x40];
    DamageList damageList;
    char aOtherFields[0x100];
    DamageCallbackStorage callback;
};

struct D2MissileHitArgsStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pAttacker;                           // +0x08
    D2DamageStrc tDamage;                            // +0x10
};

struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    void* pReserved;                                 // +0x10
    void* pArgs;                                     // +0x18
};

// 0x0000000140404330
int sub_0000000140404330(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit)
{
    D2MissileHitArgsStrc* pArgs = (D2MissileHitArgsStrc*)pAuraCallback->pArgs;

    D2DamageStrc damage;
    sub_00000001403991D0(&damage, &pArgs->tDamage);
    SUNITDMG_ExecuteEvents(pArgs->pGame, pArgs->pAttacker, pUnit, 1, &damage);
    SUNITDMG_ExecuteMissileDamage(pArgs->pGame, pArgs->pAttacker, pUnit, &damage);
    return 1;
}
