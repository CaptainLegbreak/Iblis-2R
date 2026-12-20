// Builds the armor class table once: slot 0 empty, "lit ", "med " and "hvy " next, then every armor item code (excluding one
// type) in the first free slot not reserved for its category, using the default slot table's types to keep
// compatible categories apart.
#include "D2Assert.h"

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

struct ItemRecord_0000000140288CB0
{
    char pad000[0x80];
    int dwCode;                             // 0x080
    char pad084[0x0C];
    int dwAltCode;                          // 0x090
    char pad094[0x9A];
    short wType;                            // 0x12E
    char pad130[0x90];
};

struct D2DataTablesStrc
{
    char pad0000[0x1370];
    int nItemTypes;                         // 0x1370
    char pad1374[0x0C];
    int nItemTypeStride;                    // 0x1380
    char pad1384[0x04];
    unsigned int* pItemTypeEquivalence;     // 0x1388
    char pad1390[0x15C0 - 0x1390];
    ItemRecord_0000000140288CB0* pRecords;  // 0x15C0
    unsigned long long nRecords;            // 0x15C8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct ArmorClass_0000000140288CB0
{
    int nCode;                              // 0x00
    int nType;                              // 0x04
};
extern ArmorClass_0000000140288CB0 g_0000000141EDB250[255];   // 0x0000000141EDB250
extern const ArmorClass_0000000140288CB0 g_00000001419EE130[255];   // 0x00000001419EE130
extern int g_0000000141F6CA20;   // 0x0000000141F6CA20

static inline bool CheckItemType_0000000140288CB0(D2DataTablesStrc* pTables, int nItemType, int nCheck)
{
    if (nItemType >= 0 && nItemType < pTables->nItemTypes && nCheck < pTables->nItemTypes)
        return (pTables->pItemTypeEquivalence[nItemType * pTables->nItemTypeStride + (nCheck >> 5)] &
                (1u << (nCheck & 31))) != 0;
    return false;
}

// 0x0000000140288CB0
void sub_0000000140288CB0(unsigned char nVersion)
{
    if (g_0000000141F6CA20)
        return;
    g_0000000141F6CA20 = 1;
    memset(g_0000000141EDB250, 0, sizeof(g_0000000141EDB250));
    D2_ASSERT((unsigned char)(nVersion - 1) <= 2);

    g_0000000141EDB250[1].nCode = ' til';
    g_0000000141EDB250[1].nType = 3;
    g_0000000141EDB250[2].nCode = ' dem';
    g_0000000141EDB250[2].nType = 3;
    g_0000000141EDB250[3].nCode = ' yvh';
    g_0000000141EDB250[3].nType = 3;

    D2DataTablesStrc* pTables = g_0000000141E14C40[nVersion].pDataTables;
    int nCount = 4;
    for (ItemRecord_0000000140288CB0* pRecord = pTables->pRecords, *pEnd = pTables->pRecords + pTables->nRecords;
         pRecord != pEnd; ++pRecord)
    {
        int nCode = pRecord->dwAltCode;
        if (!nCode)
            nCode = pRecord->dwCode;
        int nType = pRecord->wType;
        int bArmor = 1;
        if (!((CheckItemType_0000000140288CB0(pTables, nType, 45) || CheckItemType_0000000140288CB0(pTables, nType, 3) ||
               CheckItemType_0000000140288CB0(pTables, nType, 51) || CheckItemType_0000000140288CB0(pTables, nType, 37)) &&
              !CheckItemType_0000000140288CB0(pTables, nType, 76)))
            bArmor = 0;

        bool bKnown = false;
        for (long long i = 0; i < nCount; ++i)
        {
            if (g_0000000141EDB250[i].nCode == nCode)
            {
                bKnown = true;
                break;
            }
        }
        if (bKnown || bArmor != 1)
            continue;

        int nSlot = nCount;
        for (; nSlot < 255; ++nSlot)
        {
            int nDefault = g_00000001419EE130[nSlot].nType;
            if (CheckItemType_0000000140288CB0(pTables, nDefault, 45) && CheckItemType_0000000140288CB0(pTables, nType, 45))
                continue;
            if (CheckItemType_0000000140288CB0(pTables, nDefault, 50) && CheckItemType_0000000140288CB0(pTables, nType, 50))
                continue;
            if (!g_0000000141EDB250[nSlot].nCode)
                break;
        }
        int nUse = nSlot < 255 ? nSlot : nCount;
        g_0000000141EDB250[nUse].nCode = nCode;
        g_0000000141EDB250[nUse].nType = pRecord->wType;
        if (nCount == nUse)
            ++nCount;
    }
}
