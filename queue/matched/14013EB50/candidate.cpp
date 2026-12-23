#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    char _unk0x08[0x10 - 0x08];
    void* pUnitData;                        // 0x10
    char _unk0x18[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_14025BCE0
{
    char _unk0x00[0x80];
    int nValueA;                            // 0x80
    char _unk0x84[0x88 - 0x84];
    int nValueC;                            // 0x88
    int elite;                              // 0x8C
    char _unk0x90[0x13A - 0x90];
    bool nFlag13A;                          // 0x13A
    char _unk0x13B[0x1C0 - 0x13B];
};

struct Element_140264960
{
    char _unk0x00[0x08];
    unsigned char bUseData;                 // 0x08
    unsigned char nIndex;                   // 0x09
    unsigned char bCheckValue;              // 0x0A
    char _unk0x0B;
};

struct Tables_14013EB50
{
    char _unk0x00[0x1320];
    Element_140264960* pRecords;            // 0x1320
    int nRecords;                           // 0x1328
};

struct D2DataTablesSlotStrc
{
    Tables_14013EB50* pDataTables;
    void* pUnused08;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
uint8_t sub_000000014026E610(uint8_t nVersion, Record_14025BCE0* pRecord);   // 0x000000014026E610

__forceinline Tables_14013EB50* DATATBLS_Get(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline Element_140264960* DATATBLS_GetElement(uint8_t nVersion, int nIndex)
{
    if (!nIndex)
    {
        return nullptr;
    }
    Tables_14013EB50* pTables = DATATBLS_Get(nVersion);
    if (nIndex > pTables->nRecords)
    {
        return nullptr;
    }
    return &pTables->pRecords[nIndex];
}

inline int RECORD_GetValueSlot(Record_14025BCE0* pRecord)
{
    D2_ASSERT(pRecord);
    if (pRecord->nValueA == pRecord->nValueC)
    {
        return 1;
    }
    if (pRecord->nValueA == pRecord->elite)
    {
        return 2;
    }
    return 0;
}

struct ObjectSpawn_14013EB50
{
    D2UnitStrc* pUnit;                      // 0x00
    Record_14025BCE0* pRecord;              // 0x08
    void* pUnitData;                        // 0x10
    Element_140264960* pElement;            // 0x18
    int nValueSlot;                         // 0x20
    unsigned char nIndex;                   // 0x24

    ObjectSpawn_14013EB50(D2UnitStrc* pObject);
};

// Reads an object's record and the table entry its record leads to.
// 0x000000014013EB50
ObjectSpawn_14013EB50::ObjectSpawn_14013EB50(D2UnitStrc* pObject)
    : pUnit(pObject), pRecord(nullptr), pUnitData(nullptr), pElement(nullptr), nValueSlot(0), nIndex(0)
{
    uint8_t nVersion;
    unsigned nClassId;
    if (!pObject)
    {
        nVersion = 0;
        nClassId = ~0u;
    }
    else
    {
        nVersion = pObject->nDataSet;
        nClassId = pObject->dwClassId;
    }
    pRecord = sub_000000014025BCE0(nVersion, nClassId);
    if (pRecord->nFlag13A)
    {
        return;
    }

    pElement = DATATBLS_GetElement(nVersion, sub_000000014026E610(nVersion, pRecord));
    if (!pElement)
    {
        return;
    }

    const int nTableIndex = pElement->nIndex;
    nIndex = nTableIndex >= DATATBLS_Get(nVersion)->nRecords ? 0 : nTableIndex;
    if (pElement->bCheckValue)
    {
        nValueSlot = RECORD_GetValueSlot(pRecord);
    }
    if (pElement->bUseData)
    {
        pUnitData = pUnit->pUnitData;
    }
}
