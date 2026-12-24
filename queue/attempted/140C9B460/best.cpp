#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct BlzIntHashNode_14011B010
{
    BlzIntHashNode_14011B010* pNext;            // +0x00
    int nKey;                                   // +0x08
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // +0x00
    BlzIntHashNode_14011B010** ppBuckets;       // +0x08
    unsigned long long nSize;                   // +0x10
    float fMaxLoadFactor;                       // +0x18
};

struct Iterator_14011B010
{
    BlzIntHashNode_14011B010* pNode;            // 0x00
    BlzIntHashNode_14011B010** ppBucket;        // 0x08
    BlzIntHashNode_14011B010** ppEnd;           // 0x10
};

struct InsertResult_14011B010
{
    Iterator_14011B010 it;                      // 0x00
    bool bInserted;                             // 0x18
};

struct IntHashSet_14011B010 : BlzIntHashTable
{
    InsertResult_14011B010 Emplace(const int& key);   // 0x000000014011B010
};

inline unsigned long long Hash(const int& key)
{
    unsigned long long x = static_cast<long long>(key);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

// A queue of 8-byte entries in 64-byte blocks; the entry it returns is the new front.
struct Queue_57E710
{
    void*** map;
    unsigned long long mapSize;
    unsigned long long offset;
    unsigned long long size;

    void*& operator[](unsigned long long nPosition)
    {
        unsigned long long nIndex = offset + nPosition;
        return map[(mapSize - 1) & (nIndex >> 3)][nIndex & 7];
    }
};
unsigned long long* sub_000000014050FD00(Queue_57E710* self);   // 0x000000014050FD00

struct SelectionData_140C9B460
{
    char pad0[0x38];
    IntHashSet_14011B010 tSelected;             // 0x38
};

struct SelectionCommandVtbl_140C9B460
{
    void (*Destroy)(void* pThis, int nFlags);
};
extern const SelectionCommandVtbl_140C9B460 g_00000001416AF6E8;   // 0x00000001416AF6E8

struct Selection_140C9B460;

struct SelectionCommandBase_140C9B460
{
    const SelectionCommandVtbl_140C9B460* pVtbl;    // 0x00
    Selection_140C9B460* pOwner;                    // 0x08

    SelectionCommandBase_140C9B460(Selection_140C9B460* pSelection)
        : pOwner(pSelection)
    {
    }
};

struct SelectionCommand_140C9B460 : SelectionCommandBase_140C9B460
{
    int nKey;                                       // 0x10
    bool bRemove;                                   // 0x14

    SelectionCommand_140C9B460(Selection_140C9B460* pSelection, int nSelectionKey, bool bRemoveKey)
        : SelectionCommandBase_140C9B460(pSelection)
    {
        pVtbl = &g_00000001416AF6E8;
        nKey = nSelectionKey;
        bRemove = bRemoveKey;
    }
};

struct Selection_140C9B460
{
    SelectionData_140C9B460* pData;             // 0x00
    char pad8[0x58];
    Queue_57E710 tHistory;                      // 0x60
};

// 0x0000000140C9B460
void sub_0000000140C9B460(Selection_140C9B460* pThis, int nKey, bool bAdd, bool bNoHistory)
{
    SelectionData_140C9B460* pData = pThis->pData;
    if (!pData)
        return;

    if (bAdd)
    {
        if (nKey)
        {
            int nInsert = nKey;
            pData->tSelected.Emplace(nInsert);
        }
    }
    else if (pData->tSelected.ppBuckets)
    {
        BlzIntHashNode_14011B010** ppLink = &pData->tSelected.ppBuckets[(pData->tSelected.nBucketCount - 1) & Hash(nKey)];
        for (BlzIntHashNode_14011B010* pNode = *ppLink; pNode; pNode = *ppLink)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        BlzIntHashNode_14011B010* pNode = *ppLink;
        if (pNode)
        {
            BlzIntHashNode_14011B010* pNext = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --pData->tSelected.nSize;
        }
    }

    if (bNoHistory)
        return;

    SelectionCommand_140C9B460* pCommand = static_cast<SelectionCommand_140C9B460*>(GetAllocator()->Allocate(sizeof(SelectionCommand_140C9B460), 0x10));
    if (pCommand)
        new (pCommand) SelectionCommand_140C9B460(pThis, nKey, !bAdd);
    *reinterpret_cast<SelectionCommand_140C9B460**>(sub_000000014050FD00(&pThis->tHistory)) = pCommand;

    while (pThis->tHistory.size > 10)
    {
        SelectionCommand_140C9B460*& pOld = reinterpret_cast<SelectionCommand_140C9B460*&>(pThis->tHistory[pThis->tHistory.size - 1]);
        if (pOld)
            pOld->pVtbl->Destroy(pOld, 1);
        --pThis->tHistory.size;
    }
}
