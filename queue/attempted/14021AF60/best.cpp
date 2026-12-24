#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_140214DE0
{
    char pad000[0x12E];
    short wType;                            // 0x12E
    char pad130[0x1C0 - 0x130];
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

struct Record_140226B90
{
    char pad00[0x20];
    unsigned char nGroup;                   // 0x20
    char pad21[0xE8 - 0x21];
};
Record_140226B90* sub_0000000140226B90(uint8_t nVersion, int nId);   // 0x0000000140226B90

int sub_00000001402280F0(unsigned char version, unsigned index);   // 0x00000001402280F0

struct Entry_14021AF60
{
    char pad00[0x40];
    unsigned short nLevel;                  // 0x40
    unsigned char nKind;                    // 0x42
    unsigned char bLowGroup;                // 0x43
};

struct D2DataTablesStrc
{
    char unk0x00[0x16C0];
    Entry_14021AF60* pRecords_16C0;         // 0x16C0
    unsigned long long nRecords_16C0;       // 0x16C8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Returns the entry with the highest level not above nLevel that matches the item's kind and group, or null.
// 0x000000014021AF60
Entry_14021AF60* sub_000000014021AF60(uint8_t nVersion, uint32_t nItem, void* pUnused, unsigned short nLevel)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    long long nBest = -1;
    int nBestLevel = -1;
    Record_140214DE0* pItem = sub_0000000140214DE0(nVersion, nItem);
    int nType = -1;
    if (pItem)
        nType = pItem->wType;
    Record_140226B90* pType = sub_0000000140226B90(nVersion, nType);
    int bLowGroup = pType ? pType->nGroup < 8 : false;
    int nKind = sub_00000001402280F0(nVersion, nItem);
    D2_ASSERT(!nLevel || nLevel == 100);

    for (unsigned long long i = 0; i < pTables->nRecords_16C0; ++i)
    {
        Entry_14021AF60* pEntry = &pTables->pRecords_16C0[i];
        if (bLowGroup == pEntry->bLowGroup && nKind == pEntry->nKind && pEntry->nLevel <= nLevel
            && pEntry->nLevel >= nBestLevel)
        {
            nBestLevel = pEntry->nLevel;
            nBest = i;
        }
    }
    if (nBest == -1)
        return nullptr;
    return &pTables->pRecords_16C0[nBest];
}
