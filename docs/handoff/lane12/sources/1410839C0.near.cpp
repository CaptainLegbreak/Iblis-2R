#include <string.h>

struct TypeId_140FBD460
{
    int n;
};
struct Table_140FBD770;
struct Result_140FBD770
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    int nCount;                             // 0x0C
    int nKind;                              // 0x10
};
bool sub_0000000140FBD460(Table_140FBD770* pThis, TypeId_140FBD460 tType, unsigned int nSize, Result_140FBD770* pResult, int nKey);   // 0x0000000140FBD460
extern TypeId_140FBD460 g_0000000141EBB4D4;   // 0x0000000141EBB4D4
extern TypeId_140FBD460 g_0000000141EBB228;   // 0x0000000141EBB228

// The table that the block holds: a head, then one slot for each entry.
struct Table_1410839C0
{
    unsigned int nSlots;                    // 0x00
    int nUsed;                              // 0x04
    int nKey;                               // 0x08
    char unk0C[0x10 - 0x0C];
    // 0x18 bytes for each slot from 0x10 on
};

struct Record_1410839C0
{
    bool bActive;                           // 0x00
    TypeId_140FBD460 tType;                 // 0x04
    unsigned int nSize;                     // 0x08
    int nKey;                               // 0x0C
    void* pData;                            // 0x10
};

struct Layer_1410839C0
{
    char unk00[0x10];
    unsigned int nSlots;                    // 0x10
    char unk14[0x20 - 0x14];
};

struct Info_1410839C0
{
    char unk00[0x60];
    Layer_1410839C0* pLayers;               // 0x60
    unsigned int nLayers;                   // 0x68
};

struct Program_1410839C0
{
    char unk00[0x10];
    void* p10;                              // 0x10
    char unk18[0x38 - 0x18];
    Info_1410839C0* pInfo;                  // 0x38
};

struct Context_1410839C0
{
    char unk00[0x10];
    Record_1410839C0* pRecords;             // 0x10
    unsigned int nRecords;                  // 0x18
    char unk1C[0x98 - 0x1C];
    Program_1410839C0* pProgram;            // 0x98
};

struct Item_1410839C0
{
    char unk00[0x8];
    int nKey;                               // 0x08
};
struct Span_1410839C0
{
    const Item_1410839C0* pData;            // 0x00
    unsigned int nCount;                    // 0x08
};

__forceinline Record_1410839C0* FindRecord_1410839C0(Context_1410839C0* pContext, TypeId_140FBD460 tType, int nKey)
{
    unsigned int i = 0;
    if (i < pContext->nRecords)
    {
        do
        {
            Record_1410839C0* pRecord = &pContext->pRecords[i];
            if (pRecord->bActive && tType.n == pRecord->tType.n && pRecord->nKey == nKey)
                return pRecord;
            ++i;
        } while (i < pContext->nRecords);
    }
    return nullptr;
}
// The block in use for this type and key, or a new one; null when there is no room.
__forceinline bool GetBlock_1410839C0(Context_1410839C0* pContext, TypeId_140FBD460 tType, unsigned int nSize, int nKey, void*& pOut)
{
    Result_140FBD770 tResult;
    tResult.pData = nullptr;
    for (unsigned int i = 0; i < pContext->nRecords; ++i)
    {
        Record_1410839C0* pRecord = &pContext->pRecords[i];
        if (pRecord->bActive && tType.n == pRecord->tType.n && pRecord->nSize >= nSize && pRecord->nKey == nKey)
        {
            pOut = pRecord->pData;
            return true;
        }
    }
    if (!sub_0000000140FBD460((Table_140FBD770*)pContext, tType, nSize, &tResult, nKey))
        return false;
    pOut = tResult.pData;
    return true;
}

// Makes the table for a layer under the given key: takes the block in use for that key or a new one, clears it, and
// writes the number of slots, the count that the item's own record holds and the item's key. Hands the key back.
// 0x00000001410839C0
void sub_00000001410839C0(int** ppOut, unsigned int nLayer, int nKey, const Span_1410839C0* pItems, Context_1410839C0* pContext)
{
    Program_1410839C0* pProgram = pContext->pProgram;
    if (!pProgram || !pProgram->p10 || !pItems->pData || !pItems->nCount)
        return;
    const int nItemKey = pItems->pData->nKey;
    Info_1410839C0* pInfo = pProgram->pInfo;
    if (nLayer >= pInfo->nLayers)
        return;
    const unsigned long long nSlots = pInfo->pLayers[nLayer].nSlots;
    const TypeId_140FBD460 tFirst = g_0000000141EBB4D4;
    Record_1410839C0* pRecord = FindRecord_1410839C0(pContext, tFirst, nItemKey);
    if (!pRecord)
        return;
    const int* pCount = (const int*)pRecord->pData;
    const unsigned int nSize = nSlots * 24 + 16;
    void* pBlock;
    if (!GetBlock_1410839C0(pContext, g_0000000141EBB228, nSize, nKey, pBlock))
        return;
    Table_1410839C0* pTable = (Table_1410839C0*)pBlock;
    memset(pTable, 0, nSize);
    pTable->nSlots = nSlots;
    pTable->nUsed = *pCount;
    pTable->nKey = nItemKey;
    **ppOut = nKey;
}
