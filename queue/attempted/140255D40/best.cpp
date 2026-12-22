#include "D2Assert.h"

typedef unsigned char uint8_t;
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0x9C];
    unsigned int* pPlrStayDeathMask;        // 0x370
    unsigned int* pMonStayDeathMask;        // 0x378
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pReserved;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern int g_dwBitMasks[32];                    // 0x000000014165ABB0

struct List
{
    void* unit;                             // 0x00
    int nOwnerType;                         // 0x08
    char unk0x0C[0x10];
    int flags;                              // 0x1C
    int nState;                             // 0x20
    char unk0x24[0x44];
    List* previous;                         // 0x68
    char unk0x70[0x60];
    List* last;                             // 0xD0
};
struct Unit
{
    int type;                               // 0x00
    char unk0x04[0x84];
    List* stats;                            // 0x88
    char unk0x90[0x12D];
    uint8_t tableIndex;                     // 0x1BD
};
void STATLIST_FreeStatList(uint8_t nVersion, List* pList);   // 0x0000000140253270

__forceinline D2DataTablesStrc* GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATES_CheckStateMaskStayDeathOnUnitByStateId(Unit* pUnit, int nState)
{
    if (nState < 0 || nState >= GetDataTables(pUnit->tableIndex)->nStatesTxtRecordCount)
        return 0;
    D2DataTablesStrc* pTables = GetDataTables(pUnit->tableIndex);
    return g_dwBitMasks[nState & 31] & (pUnit->type == 1 ? pTables->pMonStayDeathMask[nState >> 5] : pTables->pPlrStayDeathMask[nState >> 5]);
}

// Frees the stat lists a dead unit doesn't keep: not an item's, not a permanent one, not one whose state stays.
// 0x0000000140255D40
void sub_0000000140255D40(Unit* pUnit)
{
    if (!pUnit)
        return;
    List* pStats = pUnit->stats;
    if (!pStats || pStats->flags >= 0)
        return;
    const uint8_t nVersion = pUnit->tableIndex;
    List* pNext;
    for (List* pList = pStats->last; pList; pList = pNext)
    {
        pNext = pList->previous;
        if (pList->nOwnerType == 4 || (pList->flags & 0x181))
            continue;
        const int nState = pList->nState;
        if (nState >= 0 && nState < GetDataTables(pUnit->tableIndex)->nStatesTxtRecordCount)
        {
            struct { D2DataTablesStrc* v; } tT = { GetDataTables(pUnit->tableIndex) }; D2DataTablesStrc*& pTables = tT.v;
            struct W_nBit_4 { int v; }; W_nBit_4 w_nBit; w_nBit.v = g_dwBitMasks[nState & 31];
            struct { int v; } tIndex = { nState >> 5 }; const int& nIndex = tIndex.v;
            if ((pUnit->type == 1 ? pTables->pMonStayDeathMask[nIndex] : pTables->pPlrStayDeathMask[nIndex]) & w_nBit.v)
                continue;
        }
        if (pList->flags >= 0)
            STATLIST_FreeStatList(nVersion, pList);
        pNext = pStats->last;
    }
}
