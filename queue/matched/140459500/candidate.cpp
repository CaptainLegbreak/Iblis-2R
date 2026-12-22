#include <new>
// 0x0000000140459500  Source/D2Game/Missiles/MissMode.cpp
// Unit-iteration callback. The arguments it is given are a damage record.
struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;
struct DamageCallbackStorage;
struct DamageAllocator;

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged); // 0x000000014005F1C0
struct Damage_1403991D0
{
    Damage_1403991D0(const Damage_1403991D0& other);   // 0x00000001403991D0
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void sub_00000001403AD3B0(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage); // 0x00000001403AD3B0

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

struct D2HitArgsStrc
{
    char unk0x00[0x10];                              // +0x00
    D2DamageStrc tDamage;                            // +0x10
};

struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    void* pReserved;                                 // +0x10
    void* pArgs;                                     // +0x18
};

// Applies a copy of the damage in the callback's arguments to the unit.
// 0x0000000140459500
int sub_0000000140459500(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;

    // The original's frame has 0x10 unused bytes in front of the damage record.
    D2HitArgsStrc tArgs;
    new (&tArgs.tDamage) Damage_1403991D0(*(const Damage_1403991D0*)pAuraCallback->pArgs);
    sub_00000001403AD3B0(pAuraCallback->pGame, pAuraCallback->pOwner, pUnit, &tArgs.tDamage);
    return 1;
}
