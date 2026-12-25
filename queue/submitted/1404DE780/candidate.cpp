#include "D2Assert.h"
#include <intrin.h>

struct Unit
{
    int type;                           // 0x000
    int classId;                        // 0x004
    char pad008[0x1B5];
    unsigned char tableIndex;           // 0x1BD
};

struct RefCount_1404DE780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

static __forceinline bool IncrementIfNonZero_1404DE780(RefCount_1404DE780* pRep)
{
    long nUses = pRep->nUses;
    while (nUses != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nUses + 1, nUses);
        if (nOld == nUses)
            return true;
        nUses = nOld;
    }
    return false;
}

struct Target;
template <class T> struct SharedRef
{
    T* pObject;                      // 0x00
    RefCount_1404DE780* pRep;           // 0x08

    __forceinline SharedRef(const SharedRef& tOther)
    {
        RefCount_1404DE780* pCount = tOther.pRep;
        pObject = tOther.pObject;
        pRep = pCount;
        if (pCount && !IncrementIfNonZero_1404DE780(pCount))
            pObject = nullptr;
    }
    __forceinline ~SharedRef()
    {
        RefCount_1404DE780* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};



struct Record_140214DE0
{
    char pad000[0x12E];
    short nItemType;                      // 0x12E
    char pad130[0x1C0 - 0x130];
};
struct Table_1404DE780
{
    Record_140214DE0* pRecords;             // 0x00
    unsigned int nRecords;                  // 0x08
};
struct D2DataTablesStrc
{
    char pad0000[0x15A0];
    Table_1404DE780 tItems;                 // 0x15A0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
Unit* PLAYER_GetWeaponForSkill(Unit* pUnit);   // 0x000000014023B720
struct sub_0000000140036BB0_StringData;
extern sub_0000000140036BB0_StringData* g_0000000141D277B8;   // 0x0000000141D277B8
void sub_0000000140512200(SharedRef<Target> tTarget, void* pProperty, int nValue);   // 0x0000000140512200

inline int ITEMS_GetTypeFromTable(unsigned char nVersion, unsigned int nId, int nDefault)
{
    for (int nOnce = 1; nOnce < 2; ++nOnce) {} 
    const Table_1404DE780* pTable = &DATATBLS_GetDataTables(nVersion)->tItems;
    if (!pTable || (unsigned int)nId >= pTable->nRecords)
        return nDefault;
    Record_140214DE0* pRecord = sub_0000000140214DE0(nVersion, nId);
    D2_ASSERT(pRecord);
    return pRecord->nItemType;
}
inline int ITEMS_GetType(Unit* pItem, int nDefault)
{
    return ITEMS_GetTypeFromTable(pItem->tableIndex, pItem->classId, nDefault);
}

// Posts the item type of the weapon that a unit holds, 30 (sword) when it holds none, for the entity the event names.
// 0x00000001404DE780
void sub_00000001404DE780(void* pUnused, SharedRef<Target> tTarget, void* pGame, Unit* pUnit)
{
    if (!pGame)
        return;
    int nValue = 30;
    if (pUnit)
    {
        if (Unit* pWeapon = PLAYER_GetWeaponForSkill(pUnit))
            nValue = ITEMS_GetType(pWeapon, nValue);
    }
    sub_0000000140512200(tTarget, &g_0000000141D277B8, nValue);
}
