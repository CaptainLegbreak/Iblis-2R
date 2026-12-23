// iblis: std:c++17
#include <emmintrin.h>

struct D2GameStrc;
struct D2CombatStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int unk0x04;                            // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    char unk0x10[0xF8];
    D2CombatStrc* pCombat;                  // 0x108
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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackStorage(const DamageCallbackStorage& tOther) : aInlineData{}
    {
        nTaggedObject = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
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
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    D2DamageStrc(const D2DamageStrc& other);   // 0x00000001403991D0

    unsigned int dwHitFlags;                // 0x000
    unsigned short wResultFlags;            // 0x004
    unsigned short wExtra;                  // 0x006
    int unk0x008[14];                       // 0x008
    DamageList damageList;                  // 0x040
    int unk0x118[7];                        // 0x118
    int nAmount;                       // 0x134
    int unk0x138[3];                        // 0x138
    int nEffectParam;                          // 0x144
    bool bHitClassActiveSet;                    // 0x148
    char unk0x149[7];
    int nOverlay;                           // 0x150
    char unk0x154[4];
    DamageCallbackStorage callback;         // 0x158
};

// A hit waiting for its frame.
struct D2CombatStrc
{
    D2GameStrc* pGame;                      // 0x000
    int dwAttackerType;                     // 0x008
    int dwAttackerId;                       // 0x00C
    int dwDefenderType;                     // 0x010
    int dwDefenderId;                       // 0x014
    D2DamageStrc tDamage;                   // 0x018
    D2CombatStrc* pNext;                    // 0x198
};

int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
int sub_0000000140283B00(D2UnitStrc* pUnit);   // 0x0000000140283B00
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs the same object under the type this unit uses
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x0000000140398940
void sub_000000014039AF60(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);   // 0x000000014039AF60
void Trigger(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pDamage, DamageCallbackStorage* pCallback);   // 0x00000001403C9D70
void sub_00000001403B6990(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pAttacker, const D2DamageStrc* pDamage, int nStat);   // 0x00000001403B6990
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0
void FreeCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);   // 0x0000000140398F00

inline bool UNITS_IsDying(const D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 2)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
        return pUnit->mode == 0;
    }
    return false;
}

// Lands the hit the attacker has waiting for this defender: tells whether it hit.
// 0x000000014039B150
bool sub_000000014039B150(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, bool bKnockback)
{
    bool bHit = false;
    if (!pAttacker || !pDefender)
        return false;
    for (D2CombatStrc* pCombat = pAttacker->pCombat; pCombat; pCombat = pCombat->pNext)
    {
    if (pCombat->dwAttackerType == pAttacker->dwUnitType && pCombat->dwAttackerId == pAttacker->dwUnitId && pCombat->dwDefenderType == pDefender->dwUnitType && pCombat->dwDefenderId == pDefender->dwUnitId)
    {
    D2DamageStrc tDamage(pCombat->tDamage);
    if (sub_0000000140283680(pAttacker, pDefender, nFlags + (pAttacker->dwUnitType == 1 ? 3 : 1), nullptr))
    {
        if (tDamage.wResultFlags & 1)
        {
            if (UNITS_IsDying(pAttacker))
                break;
            tDamage.dwHitFlags = 0x20;
            SUNITDMG_ExecuteEvents(pGame, pAttacker, pDefender, 0, &tDamage);
            if (tDamage.nOverlay > 0)
                UNITS_SetOverlay(pDefender, tDamage.nOverlay);
            if (!tDamage.bHitClassActiveSet && !(tDamage.nEffectParam & 0xF))
                tDamage.nEffectParam |= sub_0000000140283B00(pAttacker);
            if (bKnockback)
                sub_000000014039AF60(pGame, pAttacker, pDefender);
            bHit = true;
        }
        {
            DamageCallbackStorage tCallback(tDamage.callback);
            Trigger(pGame, 7, pAttacker, pDefender, &tDamage, &tCallback);
        }
        {
            DamageCallbackStorage tCallback(tDamage.callback);
            Trigger(pGame, 3, pDefender, pAttacker, &tDamage, &tCallback);
        }
        if (tDamage.wResultFlags & 1)
        {
            if (UNITS_IsDying(pAttacker))
                return bHit;
            sub_00000001403B6990(pGame, pAttacker, pDefender, &tDamage, 131);
        }
        SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pDefender, &tDamage);
    }
    FreeCombat(pGame, pAttacker, pDefender);
    goto done;
    }
    }
    return false;
done:
    return bHit;
}
