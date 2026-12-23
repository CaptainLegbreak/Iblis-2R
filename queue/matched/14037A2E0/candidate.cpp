#include "D2Assert.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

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

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    void Reset();

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
inline void DamageCallbackStorage::Reset(){sub_000000014005F1C0((Tagged14005F1C0*)this);}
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
            FOG_GetAllocator()->Free(pAllocation);
        }
    }
};

// Non-original physical scalar-range zero views retained from the complete supported Damage class.
// Layout independently corroborated by current exact3991D0 copy source; no helper rework.
struct D2DamageStrc
{
    union
    {
        struct
        {
            unsigned int dwHitFlags;                 // +0x00
            unsigned short wResultFlags;             // +0x04
            unsigned short wExtra;                   // +0x06
            int _unk0x08[4];
            int nTickCount;                          // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
            int dwEnDmgPct;                          // +0x1C
            int dwFireDamage;                        // +0x20
            int _unk24[4];
            int dwColdDamage;                        // +0x34
            int _unk38[2];
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;
            int dwFrzLen;
            int _unk0x120[9];
            int nEffectParam;                        // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
            bool bEffectEnabled;                     // +0x148
            unsigned char nConvType;                 // +0x149
            int dwConvPct;                           // +0x14C
            int _unk0x150[2];
        };
        int aTail[0x10] = {};
    };
    DamageCallbackStorage callback;                  // +0x158

    D2DamageStrc() = default;
    __forceinline ~D2DamageStrc() {}
};

struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x20[0xB10];
    unsigned int aStateBits[8];             // 0xB30
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x78];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x48];
    D2GameStrc* pUnkD8;                     // 0xD8
    char unk0xE0[0x10];
    int nLastAttackerType;                  // 0xF0
    int nLastAttackerId;                    // 0xF4
    char unk0xF8[0x30];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1C];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0[0x2D0];
    int nFlagCount;                         // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            if (nState >= 0 && nState < DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nFlagCount)
            {
                D2StatListExStrc* stats = pUnit->stats;
                if (stats && stats->dwFlags < 0)
                    return (stats->aStateBits[nState / 32] & (1u << (nState % 32))) != 0;
            }
            break;
        }
    }
    return 0;
}

void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
// iblis: differs the event, under the type this unit walks
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void SUNITDMG_KillMonster(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill);   // 0x0000000140399A60
// iblis: differs the third argument is the attacker
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->next;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}
inline D2UnitStrc* SUNIT_GetLastAttacker(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!(pUnit->secondaryFlags & 0x20000))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nLastAttackerType, pUnit->nLastAttackerId);
}

// A yes or no passed as a small class (non-original name): it leaves the home slots free, as the image has them.
struct Switch
{
    int bOn;

    __forceinline Switch(int b) : bOn(b) {}
};

// Marks a unit as uninterruptable or takes the mark away; a death held back until then happens now.
// 0x000000014037A2E0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, Switch tSet)
{
    sub_000000014029D1C0(pUnit, 54, tSet.bOn);
    D2_ASSERT(pUnit);
    D2GameStrc* pGame = pUnit->pUnkD8;
    if (!pGame)
        return;
    if (!tSet.bOn && STATES_CheckState(pUnit, 92))
    {
        sub_000000014029D1C0(pUnit, 92, 0);
        if (D2UnitStrc* pAttacker = SUNIT_GetLastAttacker(pGame, pUnit))
        {
            D2DamageStrc tDamage;
            tDamage.wResultFlags |= 2;
            SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pUnit, &tDamage);
        }
        else
            SUNITDMG_KillMonster(pGame, pUnit, nullptr, 1);
    }
    if (pUnit->dwUnitType == 1)
        EVENT_DeleteEvent(pGame, pUnit, 2);
}
