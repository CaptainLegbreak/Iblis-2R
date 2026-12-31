// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"
#include <new>

struct D2GameStrc;
struct D2DelayedDamageStrc;
struct D2UnitStrc
{
    int dwUnitType; // 0x000
    char unk0x04[0x4];
    int id; // 0x008
    char unk0x0C[0xFC];
    D2DelayedDamageStrc* pCombat; // 0x108
};

struct IAllocator_415AEB00;

struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct DamageCallbackStorage
{
    union {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct DamageListEntry
{
    int words[3];
};

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    DamageListEntry aInline[16];
    __forceinline DamageList() : pData(aInline), nSize(0)
    {
        nCapacity = 16;
        bNotOwned = 1;
    }
    __forceinline ~DamageList()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    D2DamageStrc() = default;
    D2DamageStrc(const D2DamageStrc& other);       // 0x000000014034DCB0
    D2DamageStrc& operator=(D2DamageStrc&& other); // 0x000000014034DEE0

    unsigned int dwHitFlags;     // 0x000
    unsigned short wResultFlags; // 0x004
    unsigned short wExtra;       // 0x006
    int unk0x008[14];            // 0x008
    DamageList damageList;       // 0x040
    int unk0x118[7];             // 0x118
    int nTotalDamage;            // 0x134
    int unk0x138[3];             // 0x138
    int nHitClass;               // 0x144
    bool bFixedHitClass;         // 0x148
    char unk0x149[0xF];
    DamageCallbackStorage callback; // 0x158
};

struct D2DelayedDamageStrc
{
    D2GameStrc* pGame;          // 0x000
    int nAttackerType;          // 0x008
    int nAttackerGUID;          // 0x00C
    int nDefenderType;          // 0x010
    int nDefenderGUID;          // 0x014
    D2DamageStrc tDamage;       // 0x018
    D2DelayedDamageStrc* pNext; // 0x198
};
struct AllocatorVtbl_141C1BEE0
{
    void (*pReserved)();                                                                                  // 0x00
    void* (*Alloc)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign); // 0x08
};
struct Allocator_141C1BEE0
{
    AllocatorVtbl_141C1BEE0* pVtbl; // 0x00
};
extern Allocator_141C1BEE0 allocator; // 0x0000000141C1BEE0
// iblis: differs the same record under this unit's own type name
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();          // 0x000000014075F1C0

inline void* FOG_Alloc(unsigned long long nSize)
{
    return allocator.pVtbl->Alloc(reinterpret_cast<IAllocator_415AEB00*>(&allocator), nSize, 16);
}

// Keeps a hit back: a copy of its damage goes to the head of the attacker's list, to be dealt later.
// 0x000000014034DAB0
void SUNITDMG_StoreDelayedDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, const D2DamageStrc* pDamage)
{
    D2_ASSERT(pAttacker);
    D2_ASSERT(pDefender);
    // Only players and monsters keep one; the game tests for an object (2) first, then for anything past a monster.
    if (pDefender->dwUnitType == 2 || static_cast<unsigned int>(pDefender->dwUnitType) > 1)
        return;
    sub_000000014075F1C0();
    D2DelayedDamageStrc* pDelayed = new (FOG_Alloc(sizeof(D2DelayedDamageStrc))) D2DelayedDamageStrc();
    pDelayed->pGame = pGame;
    pDelayed->nAttackerType = pAttacker->dwUnitType;
    pDelayed->nAttackerGUID = pAttacker->id;
    pDelayed->nDefenderType = pDefender->dwUnitType;
    pDelayed->nDefenderGUID = pDefender->id;
    pDelayed->tDamage = D2DamageStrc(*pDamage);
    pDelayed->pNext = pAttacker->pCombat;
    pAttacker->pCombat = pDelayed;
}
