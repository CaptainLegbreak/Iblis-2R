using U64 = unsigned long long;

struct Allocator;
struct AllocatorTable { void (*slot0)(); void* (*allocate)(Allocator*, U64, U64); };
struct Allocator { const AllocatorTable* table; };
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_1400BD060;
void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode);   // 0x00000001400BD060
struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Key_141501A90
{
    String_140035890 sFirst;                // 0x00
    String_140035890 sSecond;               // 0x28
};
bool sub_0000000141501DD0(void* pUnused, const Key_141501A90* pLeft, const Key_141501A90* pRight);   // 0x0000000141501DD0

struct Value_141501A90
{
    void* p0;
    void* p8;
};

struct MapNode_141501A90
{
    MapNode_141501A90* pParent;             // 0x00
    MapNode_141501A90* pLeft;               // 0x08
    MapNode_141501A90* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Key_141501A90 tKey;                     // 0x20
    Value_141501A90 tValue;                 // 0x70
};

struct Map_141501A90
{
    MapNode_141501A90* pRoot;               // 0x00
    MapNode_141501A90* pLeftmost;           // 0x08
    MapNode_141501A90* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    Value_141501A90& operator[](const Key_141501A90& tKey);
};

// 0x0000000141501A90
Value_141501A90& Map_141501A90::operator[](const Key_141501A90& tKey)
{
    MapNode_141501A90* pParent = (MapNode_141501A90*)this;
    MapNode_141501A90** ppSlot;
    MapNode_141501A90* pFound;
    MapNode_141501A90* pNode = pRoot;
    bool bLess;
    if (pNode)
    {
        do
        {
            pParent = pNode;
            bLess = sub_0000000141501DD0(nullptr, &tKey, &pNode->tKey);
            pNode = bLess ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (!bLess)
        {
            pFound = pParent;
            if (!sub_0000000141501DD0(nullptr, &pParent->tKey, &tKey))
                return pFound->tValue;
            ppSlot = &pParent->pRight;
            goto Insert;
        }
    }
    if (pParent != pLeftmost)
    {
        pFound = (MapNode_141501A90*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (!sub_0000000141501DD0(nullptr, &pFound->tKey, &tKey))
            return pFound->tValue;
    }
    ppSlot = &pParent->pLeft;
    pFound = pParent;
Insert:
    if (!ppSlot)
        return pFound->tValue;
    {
        Allocator* pAllocator = reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
        auto allocate = pAllocator->table->allocate;
        MapNode_141501A90* pNew = (MapNode_141501A90*)allocate(pAllocator, sizeof(MapNode_141501A90), 0x10);
        sub_000000014005CDA0(&pNew->tKey.sFirst, tKey.sFirst.pData, tKey.sFirst.nSize);
        sub_000000014005CDA0(&pNew->tKey.sSecond, tKey.sSecond.pData, tKey.sSecond.nSize);
        pNew->tValue.p0 = nullptr;
        pNew->tValue.p8 = nullptr;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_141501A90*)this)
        {
            pRoot = pNew;
            pLeftmost = pNew;
            pRightmost = pNew;
        }
        else
        {
            *ppSlot = pNew;
            if (pParent == pLeftmost && ppSlot == &pParent->pLeft)
                pLeftmost = pNew;
            if (pParent == pRightmost && ppSlot == &pParent->pRight)
                pRightmost = pNew;
        }
        sub_00000001400BD060((RBNode_1400BD060**)this, (RBNode_1400BD060*)pNew);
        return pNew->tValue;
    }
}
