struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18
};

struct Tree_140BC4C30
{
    RBNode_140820CD0* pRoot;        // 0x00
    RBNode_140820CD0* pLeftmost;    // 0x08
    RBNode_140820CD0* pRightmost;   // 0x10
};

struct Block_14081CD90;

// A block's range in the tree; a search key has no block and only an address.
struct Key_140820670
{
    Block_14081CD90* pBlock;        // 0x00
    char* pBase;                    // 0x08
};

struct Map_140820670 : Tree_140BC4C30
{
    unsigned long long Erase(const Key_140820670* pKey);   // 0x0000000140820670
};

struct Block_14081CD90
{
    void* pFree;                    // 0x00
    Key_140820670 tKey;             // 0x08
    RBNode_140820CD0 tHook;         // 0x18
    char unk0x38[0x08];
    Block_14081CD90* pNext;         // 0x40
    Block_14081CD90* pPrev;         // 0x48
    unsigned int nFree;             // 0x50
    unsigned int nSize;             // 0x54
    unsigned char nUnits;           // 0x58
};

void sub_0000000140823C20(Block_14081CD90* pBlock);   // 0x0000000140823C20

struct Cache_14081CD90
{
    Block_14081CD90* pFree;         // 0x00
    char unk0x08[0x08];
    unsigned int nLive;             // 0x10
    unsigned int nFree;             // 0x14
    char unk0x18[0x10];
    unsigned short nMaxFree;        // 0x28
};

__forceinline bool Less_14081CD90(const Key_140820670& a, const Key_140820670& b)
{
    if (a.pBlock)
        return a.pBase + a.pBlock->nSize <= b.pBase;
    if (b.pBlock)
        return b.pBase + b.pBlock->nSize < a.pBase;
    return a.pBase < b.pBase;
}

static __forceinline Block_14081CD90* BlockOf(RBNode_140820CD0* pNode)
{
    return (Block_14081CD90*)((char*)pNode - 0x18);
}

static __forceinline RBNode_140820CD0* LowerBound(RBNode_140820CD0* pHeader, const Key_140820670& tKey)
{
    RBNode_140820CD0* pNode = pHeader->pParent;
    RBNode_140820CD0* pWhere = pHeader;
    if (!pNode)
        return pHeader;
    while (pNode)
    {
        if (!Less_14081CD90(BlockOf(pNode)->tKey, tKey))
        {
            pWhere = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    return pWhere;
}

static __forceinline Block_14081CD90* Find(RBNode_140820CD0* pHeader, const Key_140820670& tKey)
{
    RBNode_140820CD0* pWhere = LowerBound(pHeader, tKey);
    if (pWhere == pHeader || Less_14081CD90(tKey, BlockOf(pWhere)->tKey))
        pWhere = pHeader;
    return BlockOf(pWhere);
}

static __forceinline void Unlink(Block_14081CD90* pBlock)
{
    Block_14081CD90* pPrev = pBlock->pPrev;
    Block_14081CD90* pNext = pBlock->pNext;
    if (pPrev)
        pPrev->pNext = pNext;
    if (pNext)
        pNext->pPrev = pPrev;
}

struct Pool_14081CD90
{
    Cache_14081CD90* pCache;        // 0x00
    unsigned int nUnit;             // 0x08
    char unk0x0C[0x04];
    RBNode_140820CD0 tHeader;       // 0x10
    Block_14081CD90* pPartial;      // 0x30

    void PushFront(Block_14081CD90* pBlock)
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
// 0x000000014081CD90
void Pool_14081CD90::Free(void* p)
{
    Key_140820670 tKey;
    tKey.pBlock = nullptr;
    tKey.pBase = (char*)p;

    Block_14081CD90* pBlock = Find(&tHeader, tKey);
    *(void**)p = pBlock->pFree;
    pBlock->pFree = p;
    ++pBlock->nFree;
    if (pBlock->nFree == pBlock->nSize / (pBlock->nUnits * nUnit))
    {
        if (pPartial == pBlock)
            pPartial = pBlock->pNext;
        Unlink(pBlock);
        ((Map_140820670*)&tHeader)->Erase(&pBlock->tKey);
        Cache_14081CD90* pC = pCache;
        --pC->nLive;
        if (pC->nFree >= pC->nMaxFree)
        {
            sub_0000000140823C20(pBlock);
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
