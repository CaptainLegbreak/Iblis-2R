// blz::map erase(first, last) (SGI red-black tree: parent +0, left +8, right +0x10, color +0x18 with black = 1; the
// tree's header is the map itself, end() == header). The node value carries a blz::vector of 0x58-byte polymorphic
// elements at +0x70.

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct MapElementVector
{
    void* pData;                // +0x00
    unsigned long long nSize;   // +0x08
    long long nCapacity;        // +0x10

    ~MapElementVector();   // 0x00000001415108A0
};

struct MapNode
{
    MapNode* pParent;           // +0x00
    MapNode* pLeft;             // +0x08
    MapNode* pRight;            // +0x10
    unsigned char nColor;       // +0x18
    unsigned char aValue[0x57]; // +0x19
    MapElementVector tElements; // +0x70
};

struct MapIterator
{
    MapNode* pNode;
};

struct Map
{
    MapNode* pRoot;             // +0x00
    MapNode* pLeftmost;         // +0x08
    MapNode* pRightmost;        // +0x10
    unsigned char nColor;       // +0x18
    unsigned long long nSize;   // +0x20

    void DoNukeSubtree(MapNode* pNode);   // 0x00000001414B1A30
    MapIterator erase(MapIterator first, MapIterator last);
};

void sub_00000001401BA720(Map* pMap, MapNode* pNode, MapNode* pParent);   // 0x00000001401BA720

static inline MapNode* Map_Increment(MapNode* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
        {
            pNode = pNode->pLeft;
        }
    }
    else
    {
        MapNode* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
        {
            pNode = pParent;
        }
    }
    return pNode;
}

static inline void Map_FreeNode(MapNode* pNode)
{
    pNode->tElements.~MapElementVector();
    DamageAllocator* pAllocator = FOG_GetAllocator();
    pAllocator->pVTable->pfFree(pAllocator, pNode);
}

// 0x000000014151FBE0
MapIterator Map::erase(MapIterator first, MapIterator last)
{
    MapNode* pHeader = (MapNode*)this;
    if (first.pNode == pLeftmost && last.pNode == pHeader)
    {
        // non-original: clear()'s DoNukeSubtree(pRoot) inlined one level (the image's copy of it comes from another unit)
        MapNode* pNode = pRoot;
        while (pNode)
        {
            DoNukeSubtree(pNode->pLeft);
            MapNode* pRight = pNode->pRight;
            Map_FreeNode(pNode);
            pNode = pRight;
        }
        pLeftmost = pHeader;
        pRoot = nullptr;
        nSize = 0;
        pRightmost = pHeader;
        MapIterator tEnd = { pHeader };
        return tEnd;
    }

    while (first.pNode != last.pNode)
    {
        MapNode* z = first.pNode;
        MapNode* pNext = Map_Increment(z);
        MapNode* pSuccessor = Map_Increment(z);

        MapNode* y = z;
        MapNode* x;
        MapNode* xParent;
        if (z->pLeft && z->pRight)
        {
            y = pSuccessor;
            x = y->pRight;
            z->pLeft->pParent = y;
            y->pLeft = z->pLeft;
            if (z->pRight != y)
            {
                xParent = y->pParent;
                if (x)
                {
                    x->pParent = y->pParent;
                }
                y->pParent->pLeft = x;
                y->pRight = z->pRight;
                z->pRight->pParent = y;
            }
            else
            {
                xParent = y;
            }

            if (pRoot == z)
            {
                pRoot = y;
            }
            else if (z->pParent->pLeft == z)
            {
                z->pParent->pLeft = y;
            }
            else
            {
                z->pParent->pRight = y;
            }
            y->pParent = z->pParent;
            const unsigned char nColor = y->nColor;
            y->nColor = z->nColor;
            z->nColor = nColor;
            y = z;
        }
        else
        {
            x = !z->pLeft ? z->pRight : z->pLeft;
            xParent = z->pParent;
            if (x)
            {
                x->pParent = xParent;
            }
            if (pRoot == z)
            {
                pRoot = x;
            }
            else if (z->pParent->pLeft == z)
            {
                z->pParent->pLeft = x;
            }
            else
            {
                z->pParent->pRight = x;
            }

            if (pLeftmost == z)
            {
                if (!z->pRight)
                {
                    pLeftmost = z->pParent;
                }
                else
                {
                    MapNode* pMin = x;
                    while (pMin->pLeft)
                    {
                        pMin = pMin->pLeft;
                    }
                    pLeftmost = pMin;
                }
            }
            if (pRightmost == z)
            {
                if (!z->pLeft)
                {
                    pRightmost = z->pParent;
                }
                else
                {
                    MapNode* pMax = x;
                    while (pMax->pRight)
                    {
                        pMax = pMax->pRight;
                    }
                    pRightmost = pMax;
                }
            }
        }

        if (y->nColor == 1)
        {
            sub_00000001401BA720(this, x, xParent);
        }
        Map_FreeNode(y);
        --nSize;
        first.pNode = pNext;
    }
    return first;
}
