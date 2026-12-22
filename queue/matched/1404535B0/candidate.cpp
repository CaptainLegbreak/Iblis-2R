// Source/D2Game/Skills/SkillWar.cpp
// Damage flag nomenclature cross-checked against D2MOO (MIT). Storage layouts are x64.

#include "D2Assert.h"

struct BloodOathHitContext;
struct D2GameStrc;
struct D2UnitStrc;

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];    // 0x00
        unsigned long long nTaggedObject;   // 0x00
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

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

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();                 // 0x00
    void (*pfFree)(DamageAllocator*, void*); // 0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;   // 0x00
};

struct DamageListEntry { int aWords[3]; };

struct DamageList
{
    DamageListEntry* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0xC0];                     // 0x18

    __forceinline DamageList() : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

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
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int nField0008;
    int nField000c;
    int nField0010;
    int nField0014;
    int nField0018;
    int nField001c;
    int nField0020;
    int nField0024;
    int nField0028;
    int nField002c;
    int nField0030;
    int nField0034;
    int nField0038;
    int nField003c;
    DamageList damageList;                  // 0x40
    int nField0118;
    int nField011c;
    int nField0120;
    int nField0124;
    int nField0128;
    int nField012c;
    int nField0130;
    int nAmount;
    int nField0138;
    int nField013c;
    int nField0140;
    int nEffectParam;
    bool bHitClassActiveSet;
    unsigned char nField0149;
    unsigned short nField014a;
    unsigned int nField014c;
    char unk0x150[0x8];
    DamageCallbackStorage callback;         // 0x158
};

struct BloodOathHitContext
{
    int nAmount;                            // 0x00
    int nRemaining;                         // 0x04
    int nEffectParam;                       // 0x08
    char unk0x0C[0x4];
    D2UnitStrc* pSource;                    // 0x10
};

void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pSource, D2UnitStrc* pTarget, int nArg4, D2DamageStrc* pDamage);   // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pSource, D2UnitStrc* pTarget, D2DamageStrc* pDamage);   // 0x000000014039A0C0

// 0x00000001404535B0
void sub_00000001404535B0_ApplyBloodOathHit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, BloodOathHitContext* pContext)
{
    if (!pTarget || !pContext || pContext->nRemaining <= 0)
        return;

    --pContext->nRemaining;
    D2DamageStrc tDamage{};
    tDamage.dwHitFlags = 0x1000;
    tDamage.nEffectParam = pContext->nEffectParam;
    tDamage.wResultFlags = 0x4021;
    tDamage.nAmount = pContext->nAmount;
    tDamage.callback.nTaggedObject = 1;
    tDamage.bHitClassActiveSet = true;

    SUNITDMG_ExecuteEvents(pGame, pContext->pSource, pTarget, 0, &tDamage);
    SUNITDMG_ExecuteMissileDamage(pGame, pContext->pSource, pTarget, &tDamage);
}
