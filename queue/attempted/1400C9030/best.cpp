#include "D2Assert.h"
struct D2DataTablesStrc
{
    char unk0x00[0xF60];
    int nMonStatsTxtRecordCount;            // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct ModeCounters_1400CC6B0
{
    int aFirst[20];                         // 0x00
    int aSecond[20];                        // 0x50
};
extern ModeCounters_1400CC6B0* g_0000000141D22A88;   // 0x0000000141D22A88
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int dwAnimMode;                         // 0x00C
    char pad010[0x30];
    void* pAnimSeq;                         // 0x040
    char pad048[0x10];
    int nSeqMode;                           // 0x058
    char pad05C[0x161];
    unsigned char tableIndex;               // 0x1BD
};
struct Unit2D69D0;
void D2COMMON_11013_ConvertMode(Unit2D69D0* pUnit, int* pType, int* pClass, int* pMode);   // 0x000000014024CFD0
int sub_00000001400C8BC0(Unit* pUnit, int nMode, int nArg3);   // 0x00000001400C8BC0
struct Block_1400C9030
{
    int nUnitType;                          // 0x00
    int nMode;                              // 0x04
    int nClass;                             // 0x08
    char pad0C[0x14];
    unsigned char bFailed : 1;              // 0x20
    char pad21[0x8F];
    void** ppAsyncData;                     // 0xB0
};
struct Node_140C230E0
{
    Block_1400C9030* pBlock;                // 0x00
    char pad08[0x28];
    Node_140C230E0* pNext;                  // 0x30
};
extern Node_140C230E0* g_0000000141DBBA00;   // 0x0000000141DBBA00

inline int GetUnitType(Unit* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
inline int GetClassId(Unit* pUnit) { return pUnit ? pUnit->dwClassId : -1; }
inline int GetAnimOrSeqMode(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    if ((unsigned int)pUnit->dwUnitType <= 1 && pUnit->pAnimSeq)
        return pUnit->nSeqMode;
    return pUnit->dwAnimMode;
}
inline unsigned char GetVersion(Unit* pUnit) { return pUnit ? pUnit->tableIndex : 0; }
inline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int IsLoading(int nUnitType, int nMode, int nClass)
{
    Node_140C230E0* pNode = g_0000000141DBBA00;
    while (pNode)
    {
        Block_1400C9030* pBlock = pNode->pBlock;
        if (pBlock && !pBlock->bFailed && pBlock->nClass == nClass && pBlock->nMode == nMode && pBlock->nUnitType == nUnitType)
        {
            void** ppData = pBlock->ppAsyncData;
            D2_ASSERT(ppData);
            if (!*ppData)
                return 1;
        }
        pNode = pNode->pNext;
    }
    return 0;
}

// Loads the pictures of a monster's mode ahead: asks for them once, and notes when all of them are there.
// 0x00000001400C9030
void sub_00000001400C9030(Unit* pUnit, int nMode, int nArg3)
{
    int nUnitType = GetUnitType(pUnit);
    int nClass = GetClassId(pUnit);
    int nUnitMode = GetAnimOrSeqMode(pUnit);
    D2COMMON_11013_ConvertMode(reinterpret_cast<Unit2D69D0*>(pUnit), &nUnitType, &nClass, &nUnitMode);
    if (nClass >= GetTables(GetVersion(pUnit))->nMonStatsTxtRecordCount)
        return;
    if (g_0000000141D22A88[nClass].aFirst[nMode] != 0)
        return;
    int bLoaded = 1;
    if (g_0000000141D22A88[nClass].aSecond[nMode] == 0)
    {
        if (sub_00000001400C8BC0(pUnit, nMode, nArg3) != 1)
            bLoaded = 0;
        if (bLoaded == 0)
        {
            g_0000000141D22A88[nClass].aSecond[nMode] = 0;
            g_0000000141D22A88[nClass].aFirst[nMode] = 0;
            return;
        }
        else
            g_0000000141D22A88[nClass].aSecond[nMode] = 1;
        return;
    }
    if (!IsLoading(nUnitType, nMode, nClass))
        g_0000000141D22A88[nClass].aFirst[nMode] = 1;
}
