using U64 = unsigned long long;

struct Allocator;
struct AllocatorTable { void (*slot0)(); void* (*allocate)(Allocator*, U64, U64); };
struct Allocator { const AllocatorTable* table; };
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1400A60F0;
void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode);   // 0x00000001400A60F0
struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Key_141473450
{
    String_1400357E0 sFirst;                // 0x00
    String_1400357E0 sSecond;               // 0x28
};
bool sub_0000000141473790(void* pUnused, const Key_141473450* pLeft, const Key_141473450* pRight);   // 0x0000000141473790

struct Value_141473450
{
    void* p0;
    void* p8;
};

struct MapNode_141473450
{
    MapNode_141473450* pParent;             // 0x00
    MapNode_141473450* pLeft;               // 0x08
    MapNode_141473450* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Key_141473450 tKey;                     // 0x20
    Value_141473450 tValue;                 // 0x70
};

struct Map_141473450
{
    MapNode_141473450* pRoot;               // 0x00
    MapNode_141473450* pLeftmost;           // 0x08
    MapNode_141473450* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    Value_141473450& operator[](const Key_141473450& tKey);
};

// 0x0000000141473450
Value_141473450& Map_141473450::operator[](const Key_141473450& tKey)
{
    MapNode_141473450* pParent = (MapNode_141473450*)this;
    MapNode_141473450** ppSlot;
    MapNode_141473450* pFound;
    MapNode_141473450* pNode = pRoot;
    bool bLess;
    if (pNode)
    {
        do
        {
            pParent = pNode;
            bLess = sub_0000000141473790(nullptr, &tKey, &pNode->tKey);
            pNode = bLess ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (!bLess)
        {
            pFound = pParent;
            if (!sub_0000000141473790(nullptr, &pParent->tKey, &tKey))
                return pFound->tValue;
            ppSlot = &pParent->pRight;
            goto Insert;
        }
    }
    if (pParent != pLeftmost)
    {
        pFound = (MapNode_141473450*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (!sub_0000000141473790(nullptr, &pFound->tKey, &tKey))
            return pFound->tValue;
    }
    ppSlot = &pParent->pLeft;
    pFound = pParent;
Insert:
    if (!ppSlot)
        return pFound->tValue;
    {
        Allocator* pAllocator = reinterpret_cast<Allocator*>(sub_0000000140B3AC60());
        auto allocate = pAllocator->table->allocate;
        MapNode_141473450* pNew = (MapNode_141473450*)allocate(pAllocator, sizeof(MapNode_141473450), 0x10);
        sub_000000014005CDB0(&pNew->tKey.sFirst, tKey.sFirst.pData, tKey.sFirst.nSize);
        sub_000000014005CDB0(&pNew->tKey.sSecond, tKey.sSecond.pData, tKey.sSecond.nSize);
        pNew->tValue.p0 = nullptr;
        pNew->tValue.p8 = nullptr;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_141473450*)this)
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
        sub_00000001400A60F0((RBNode_1400A60F0**)this, (RBNode_1400A60F0*)pNew);
        return pNew->tValue;
    }
}
