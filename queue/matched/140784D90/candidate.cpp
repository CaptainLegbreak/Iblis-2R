// One side of a record's link to a body: the body, and the keys of the previous and next records in that body's
// list. A key is the record index times two plus the side.
struct Edge_140784D90
{
    int nBody;                      // 0x00
    int nPrev;                      // 0x04
    int nNext;                      // 0x08
};

struct Record_140763F80
{
    char unk0x00[0xC];
    int nNextFree;                  // 0x0C
    char unk0x10[0x4];
    Edge_140784D90 aEdges[2];       // 0x14
    char unk0x2C[0x4];
    void* pPoints;                  // 0x30
    int nPointCount;                // 0x38
    int nSlot;                      // 0x3C
    char unk0x40[0xC];
    int nIndex;                     // 0x4C
    bool bOwned;                    // 0x50
    char unk0x51[0x58 - 0x51];
};

struct Body_140784D90
{
    char unk0x00[0x30];
    int nHeadKey;                   // 0x30
    int nRecordCount;               // 0x34
    char unk0x38[0xA0 - 0x38];
};

struct FreeNode_140784D90
{
    FreeNode_140784D90* pNext;
};

struct FreeList_140784D90
{
    FreeNode_140784D90* pHead;
    char unk0x08[0x18];
};

struct SlotA_140784D90
{
    int nNextFree;
    char unk0x04[0x14];
};

struct SlotB_140784D90
{
    int nNextFree;
    char unk0x04[0x3C];
};

struct Pool_140763F80
{
    char unk0x000[0xC0];
    FreeList_140784D90 aPointLists[3];  // 0xC0
    char unk0x120[0x628 - 0x120];
    Body_140784D90* pBodies;        // 0x628
    char unk0x630[0x6B8 - 0x630];
    Record_140763F80* pRecords;     // 0x6B8
    int nUsed;                      // 0x6C0
    char unk0x6C4[8];
    int nFreeHead;                  // 0x6CC
    SlotA_140784D90* pSlotsA;       // 0x6D0
    int nUsedA;                     // 0x6D8
    char unk0x6DC[8];
    int nFreeA;                     // 0x6E4
    SlotB_140784D90* pSlotsB;       // 0x6E8
    int nUsedB;                     // 0x6F0
    char unk0x6F4[8];
    int nFreeB;                     // 0x6FC
    char unk0x700[0x800 - 0x700];
    int* pIndexMap;                 // 0x800
};

struct Owner_140791D30;
struct BlockAllocator_140791D30;
void sub_0000000140791D30(Owner_140791D30* pThis, BlockAllocator_140791D30* pAllocator);   // 0x0000000140791D30

// Unlinks a record from the lists of both its bodies, gives back its point block and its slot, and clears its index.
// 0x0000000140784D90
void sub_0000000140784D90(Record_140763F80* pRecord, Pool_140763F80* pPool)
{
    Body_140784D90* pBodyA = pPool->pBodies + pRecord->aEdges[0].nBody;
    Body_140784D90* pBodyB = pPool->pBodies + pRecord->aEdges[1].nBody;

    int nPrevA = pRecord->aEdges[0].nPrev;
    int nNextA = pRecord->aEdges[0].nNext;
    if (nPrevA != -1)
        pPool->pRecords[nPrevA >> 1].aEdges[nPrevA & 1].nNext = nNextA;
    if (nNextA != -1)
        pPool->pRecords[nNextA >> 1].aEdges[nNextA & 1].nPrev = nPrevA;
    int nKeyA = pRecord->nNextFree * 2;
    if (nKeyA == pBodyA->nHeadKey)
        pBodyA->nHeadKey = nNextA;
    --pBodyA->nRecordCount;

    int nPrevB = pRecord->aEdges[1].nPrev;
    int nNextB = pRecord->aEdges[1].nNext;
    if (nPrevB != -1)
        pPool->pRecords[nPrevB >> 1].aEdges[nPrevB & 1].nNext = nNextB;
    if (nNextB != -1)
        pPool->pRecords[nNextB >> 1].aEdges[nNextB & 1].nPrev = nPrevB;
    int nKeyB = pRecord->nNextFree * 2 + 1;
    if (nKeyB == pBodyB->nHeadKey)
        pBodyB->nHeadKey = nNextB;
    --pBodyB->nRecordCount;

    if (pRecord->nPointCount > 0)
    {
        FreeNode_140784D90* pNode = (FreeNode_140784D90*)pRecord->pPoints;
        switch (pRecord->nPointCount)
        {
        case 1:
            pNode->pNext = pPool->aPointLists[0].pHead;
            pPool->aPointLists[0].pHead = pNode;
            break;
        case 2:
            pNode->pNext = pPool->aPointLists[1].pHead;
            pPool->aPointLists[1].pHead = pNode;
            break;
        case 3:
            pNode->pNext = pPool->aPointLists[2].pHead;
            pPool->aPointLists[2].pHead = pNode;
            break;
        }
        pRecord->pPoints = nullptr;
        pRecord->nPointCount = 0;
    }

    if (!pRecord->bOwned)
    {
        int nSlot = pRecord->nSlot;
        pPool->pSlotsA[nSlot].nNextFree = pPool->nFreeA;
        --pPool->nUsedA;
        pPool->nFreeA = nSlot;
    }
    else
    {
        sub_0000000140791D30((Owner_140791D30*)&pPool->pSlotsB[pRecord->nSlot], (BlockAllocator_140791D30*)pPool);
        int nSlot = pRecord->nSlot;
        pPool->pSlotsB[nSlot].nNextFree = pPool->nFreeB;
        --pPool->nUsedB;
        pPool->nFreeB = nSlot;
    }

    if (pRecord->nIndex != -1)
    {
        pPool->pIndexMap[pRecord->nIndex] = -1;
        pRecord->nIndex = -1;
    }
}
