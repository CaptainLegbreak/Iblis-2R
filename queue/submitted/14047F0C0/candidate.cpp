#include <string.h>

struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;
struct DamageCallbackStorage;
struct DamageAllocator;

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged); // 0x000000014005F1C0
void Damage_1403991D0(D2DamageStrc* pDestination, const D2DamageStrc* pSource); // 0x00000001403991D0
// iblis: differs the copy constructor, called as a function on this unit's own view of the damage
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct D2AuraCallbackStrc;
int sub_000000014047E0D0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit); // 0x000000014047E0D0
void sub_000000014047EE30(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage); // 0x000000014047EE30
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

struct AuraArgs
{
    int nField00;                                    // +0x00
    int nSkillId;                                    // +0x04
    int nSkillLevel;                                 // +0x08
    int nLength;                                     // +0x0C
    int nState;                                      // +0x10
    int aStat[6];                                    // +0x14
    int aValue[6];                                   // +0x2C
    char unk0x44[0x8];                               // +0x44
    int bApplyState;                                 // +0x4C
    D2DamageStrc* pDamage;                           // +0x50
};

// what the state callback gets: fourteen stats with their values
struct StateArgs
{
    int nField00;                                    // +0x00
    int nSkillId;                                    // +0x04
    int nSkillLevel;                                 // +0x08
    int nLength;                                     // +0x0C
    int nState;                                      // +0x10
    int aStat[14];                                   // +0x14
    int aValue[14];                                  // +0x4C
    char unk0x84[0x1C];                              // +0x84
};

struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    void* pReserved;                                 // +0x10
    void* pArgs;                                     // +0x18
};

inline void SKILLS_ApplyAuraState(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, AuraArgs* pArgs)
{
    StateArgs tArgs;
    memset(&tArgs, 0, sizeof(tArgs));
    tArgs.nField00 = pArgs->nField00;
    tArgs.nSkillId = pArgs->nSkillId;
    tArgs.nSkillLevel = pArgs->nSkillLevel;
    tArgs.nLength = pArgs->nLength;
    tArgs.nState = pArgs->nState;
    for (int i = 0; i < 6; ++i)
    {
        tArgs.aStat[i] = pArgs->aStat[i];
        tArgs.aValue[i] = pArgs->aValue[i];
    }
    D2AuraCallbackStrc tCallback;
    tCallback.pArgs = &tArgs;
    tCallback.pOwner = pOwner;
    tCallback.pGame = pGame;
    sub_000000014047E0D0(&tCallback, pUnit);
}

// Area callback: puts the state on the target when the skill has one, then hits it when the skill has damage.
// 0x000000014047F0C0
int sub_000000014047F0C0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit)
{
    AuraArgs* pArgs = (AuraArgs*)pAuraCallback->pArgs;
    D2GameStrc* pGame = pAuraCallback->pGame;
    D2UnitStrc* pOwner = pAuraCallback->pOwner;
    if (pArgs->bApplyState)
        SKILLS_ApplyAuraState(pGame, pOwner, pUnit, pArgs);
    if (pArgs->pDamage)
    {
        D2DamageStrc damage;
        Damage_1403991D0(&damage, pArgs->pDamage);
        sub_000000014047EE30(pGame, pOwner, pUnit, pArgs->nSkillId, pArgs->nSkillLevel, &damage);
        SUNITDMG_ExecuteEvents(pGame, pOwner, pUnit, 1, &damage);
        SUNITDMG_ExecuteMissileDamage(pGame, pOwner, pUnit, &damage);
    }
    return 1;
}
