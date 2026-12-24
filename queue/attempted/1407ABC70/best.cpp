struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18
};

struct Tree_140B4A8F0
{
    RBNode_1407AFBB0* pRoot;        // 0x00
    RBNode_1407AFBB0* pLeftmost;    // 0x08
    RBNode_1407AFBB0* pRightmost;   // 0x10
};

struct Block_1407ABC70;

// A block's range in the tree; a search key has no block and only an address.
struct Key_1407AF550
{
    Block_1407ABC70* pBlock;        // 0x00
    char* pBase;                    // 0x08
};

struct Map_1407AF550 : Tree_140B4A8F0
{
    unsigned long long Erase(const Key_1407AF550* pKey);   // 0x00000001407AF550
};

struct Block_1407ABC70
{
    void* pFree;                    // 0x00
    Key_1407AF550 tKey;             // 0x08
    RBNode_1407AFBB0 tHook;         // 0x18
    char unk0x38[0x08];
    Block_1407ABC70* pNext;         // 0x40
    Block_1407ABC70* pPrev;         // 0x48
    unsigned int nFree;             // 0x50
    unsigned int nSize;             // 0x54
    unsigned char nUnits;           // 0x58
};

void sub_00000001407B2B00(Block_1407ABC70* pBlock);   // 0x00000001407B2B00

struct Cache_1407ABC70
{
    Block_1407ABC70* pFree;         // 0x00
    char unk0x08[0x08];
    unsigned int nLive;             // 0x10
    unsigned int nFree;             // 0x14
    char unk0x18[0x10];
    unsigned short nMaxFree;        // 0x28
};

__forceinline bool Less_1407ABC70(const Key_1407AF550& a, const Key_1407AF550& b)
{
    if (a.pBlock)
        return a.pBase + a.pBlock->nSize <= b.pBase;
    if (b.pBlock)
        return b.pBase + b.pBlock->nSize < a.pBase;
    return a.pBase < b.pBase;
}

static __forceinline Block_1407ABC70* BlockOf(RBNode_1407AFBB0* pNode)
{
    return (Block_1407ABC70*)((char*)pNode - 0x18);
}

static __forceinline RBNode_1407AFBB0* LowerBound(RBNode_1407AFBB0* pHeader, const Key_1407AF550& tKey)
{
    RBNode_1407AFBB0* pNode = pHeader->pParent;
    RBNode_1407AFBB0* pWhere = pHeader;
    if (!pNode)
        return pHeader;
    while (pNode)
    {
        if (!Less_1407ABC70(BlockOf(pNode)->tKey, tKey))
        {
            pWhere = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    return pWhere;
}

static __forceinline Block_1407ABC70* Find(RBNode_1407AFBB0* pHeader, const Key_1407AF550& tKey)
{
    RBNode_1407AFBB0* pWhere = LowerBound(pHeader, tKey);
    if (pWhere == pHeader || Less_1407ABC70(tKey, BlockOf(pWhere)->tKey))
        pWhere = pHeader;
    return BlockOf(pWhere);
}

static __forceinline void Unlink(Block_1407ABC70* pBlock)
{
    Block_1407ABC70* pPrev = pBlock->pPrev;
    Block_1407ABC70* pNext = pBlock->pNext;
    if (pPrev)
        pPrev->pNext = pNext;
    if (pNext)
        pNext->pPrev = pPrev;
}

struct Pool_1407ABC70
{
    Cache_1407ABC70* pCache;        // 0x00
    unsigned int nUnit;             // 0x08
    char unk0x0C[0x04];
    RBNode_1407AFBB0 tHeader;       // 0x10
    Block_1407ABC70* pPartial;      // 0x30

    void PushFront(Block_1407ABC70* pBlock)
    {
        if (pBlock == pPartial)
            return;
        pBlock->pNext = pPartial;
        pBlock->pPrev = nullptr;
        if (pPartial)
            pPartial->pPrev = pBlock;
        pPartial = pBlock;
    }

    void Free(void* p);
};

// Returns an item to the block that holds it, and gives the block back once it is empty.
// 0x00000001407ABC70
void Pool_1407ABC70::Free(void* p)
{
    Key_1407AF550 tKey;
    tKey.pBlock = nullptr;
    tKey.pBase = (char*)p;

    Block_1407ABC70* pBlock = Find(&tHeader, tKey);
    *(void**)p = pBlock->pFree;
    pBlock->pFree = p;
    ++pBlock->nFree;
    if (pBlock->nFree == pBlock->nSize / (pBlock->nUnits * nUnit))
    {
        if (pPartial == pBlock)
            pPartial = pBlock->pNext;
        Unlink(pBlock);
        ((Map_1407AF550*)&tHeader)->Erase(&pBlock->tKey);
        Cache_1407ABC70* pC = pCache;
        --pC->nLive;
        if (pC->nFree >= pC->nMaxFree)
        {
            sub_00000001407B2B00(pBlock);
            return;
        }
        pBlock->pNext = pC->pFree;
        ++pC->nFree;
        pC->pFree = pBlock;
    }
    else if (pBlock->nFree == 1)
        PushFront(pBlock);
    else if (pPartial && pBlock != pPartial && pBlock->nFree < pPartial->nFree)
    {
        Unlink(pBlock);
        PushFront(pBlock);
    }
}
