// Caps a value by the townsperson's entry in a data table (indexed by the mercenary act of its row in the
// townspeople table), unless the game's flag at 0x104 is set.
#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char b104;                     // 0x104
    char p105;
    unsigned char nVersion;                 // 0x106
};

// What each townsperson offers.
struct Row
{
    short id;                               // 0x00
    char unk0x02[0x5];
    unsigned char bMercenaries;             // 0x07
    char unk0x08[0x2];
    unsigned char nMercAct;                 // 0x0A
    char unk0x0B[0x11];
};
extern Row g_00000001419EEB50[43];   // 0x00000001419EEB50

struct Record_8C
{
    char p00[8];
    int nValue;                             // 0x08
    char p0C[0x80];
};

struct D2DataTablesStrc
{
    char unk0x00[0x100];
    Record_8C* pRecords_100;                // 0x100
    unsigned long long nRecords_100;        // 0x108
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline Row* SUNITNPC_GetTableEntry(int nNpc)
{
    Row* pEntry = nullptr;
    for (int i = 0; i < 43; ++i)
    {
        if (pEntry)
            break;
        if (g_00000001419EEB50[i].id == nNpc)
            pEntry = &g_00000001419EEB50[static_cast<unsigned int>(i)];
    }
    return pEntry;
}

// 0x00000001403BC910
int sub_00000001403BC910(D2GameStrc* pGame, D2UnitStrc* pNpc, int nValue)
{
    if (pGame->b104)
        return nValue;
    Row* pEntry = SUNITNPC_GetTableEntry(UNITS_GetClassId(pNpc));
    if (!pEntry)
        return nValue;
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(pGame->nVersion);
    const unsigned long long nIndex = pEntry->nMercAct;
    if (nIndex >= pTables->nRecords_100)
        return nValue;
    Record_8C* pRecord = &pTables->pRecords_100[nIndex];
    if (pRecord->nValue < nValue)
        nValue = pRecord->nValue;
    return nValue;
}
