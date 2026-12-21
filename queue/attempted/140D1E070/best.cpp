#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BlzIntHashNode_140140430
{
    BlzIntHashNode_140140430* pNext;            // +0x00
    int nKey;                                   // +0x08
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // +0x00
    BlzIntHashNode_140140430** ppBuckets;       // +0x08
    unsigned long long nSize;                   // +0x10
    float fMaxLoadFactor;                       // +0x18
};

struct Iterator_140140430
{
    BlzIntHashNode_140140430* pNode;            // 0x00
    BlzIntHashNode_140140430** ppBucket;        // 0x08
    BlzIntHashNode_140140430** ppEnd;           // 0x10
};

struct InsertResult_140140430
{
    Iterator_140140430 it;                      // 0x00
    bool bInserted;                             // 0x18
};

struct IntHashSet_140140430 : BlzIntHashTable
{
    InsertResult_140140430 Emplace(const int& key);   // 0x0000000140140430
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
unsigned long long* sub_000000014057E710(Queue_57E710* self);   // 0x000000014057E710

struct SelectionData_140D1E070
{
    char pad0[0x38];
    IntHashSet_140140430 tSelected;             // 0x38
};

struct SelectionCommandVtbl_140D1E070
{
    void (*Destroy)(void* pThis, int nFlags);
};
extern const SelectionCommandVtbl_140D1E070 g_000000014179CDD8;   // 0x000000014179CDD8

struct Selection_140D1E070;

struct SelectionCommandBase_140D1E070
{
    const SelectionCommandVtbl_140D1E070* pVtbl;    // 0x00
    Selection_140D1E070* pOwner;                    // 0x08

    SelectionCommandBase_140D1E070(Selection_140D1E070* pSelection)
        : pOwner(pSelection)
    {
    }
};

struct SelectionCommand_140D1E070 : SelectionCommandBase_140D1E070
{
    int nKey;                                       // 0x10
    bool bRemove;                                   // 0x14

    SelectionCommand_140D1E070(Selection_140D1E070* pSelection, int nSelectionKey, bool bRemoveKey)
        : SelectionCommandBase_140D1E070(pSelection)
    {
        pVtbl = &g_000000014179CDD8;
        nKey = nSelectionKey;
        bRemove = bRemoveKey;
    }
};

struct Selection_140D1E070
{
    SelectionData_140D1E070* pData;             // 0x00
    char pad8[0x58];
    Queue_57E710 tHistory;                      // 0x60
};

// 0x0000000140D1E070
void sub_0000000140D1E070(Selection_140D1E070* pThis, int nKey, bool bAdd, bool bNoHistory)
{
    SelectionData_140D1E070* pData = pThis->pData;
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
        BlzIntHashNode_140140430** ppLink = &pData->tSelected.ppBuckets[(pData->tSelected.nBucketCount - 1) & Hash(nKey)];
        for (BlzIntHashNode_140140430* pNode = *ppLink; pNode; pNode = *ppLink)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        BlzIntHashNode_140140430* pNode = *ppLink;
        if (pNode)
        {
            BlzIntHashNode_140140430* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --pData->tSelected.nSize;
        }
    }

    if (bNoHistory)
        return;

    SelectionCommand_140D1E070* pCommand = static_cast<SelectionCommand_140D1E070*>(GetAllocator()->Allocate(sizeof(SelectionCommand_140D1E070), 0x10));
    if (pCommand)
        new (pCommand) SelectionCommand_140D1E070(pThis, nKey, !bAdd);
    *reinterpret_cast<SelectionCommand_140D1E070**>(sub_000000014057E710(&pThis->tHistory)) = pCommand;

    while (pThis->tHistory.size > 10)
    {
        SelectionCommand_140D1E070*& pOld = reinterpret_cast<SelectionCommand_140D1E070*&>(pThis->tHistory[pThis->tHistory.size - 1]);
        if (pOld)
            pOld->pVtbl->Destroy(pOld, 1);
        --pThis->tHistory.size;
    }
}
