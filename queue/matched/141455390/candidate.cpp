struct IAllocator_415AEB00;
typedef void* (*AllocFn_141455390)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_141455390 { void* pSlot0; AllocFn_141455390 pfnAlloc; };
struct IAllocator_415AEB00 { AllocatorVtbl_141455390* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                         // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                    // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pThis, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Pair_141455390
{
    String_1400357E0 tKey;                 // 0x00
    String_1400357E0 tValue;                // 0x28

    __forceinline void CopyFrom(const Pair_141455390& o)
    {
        sub_000000014005CDB0(&tKey, o.tKey.pData, o.tKey.nLength);
        sub_000000014005CDB0(&tValue, o.tValue.pData, o.tValue.nLength);
    }
};

// A red-black tree node that maps one string to another.
struct Node_141455390
{
    Node_141455390* pParent;                // 0x00
    Node_141455390* pLeft;                  // 0x08
    Node_141455390* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
    Pair_141455390 tPair;                   // 0x20
};

struct Tree_141455390;

// The key and value are copied through an inlined member of the node's pair: its this-pointer takes rbx (saved, then
// folded away), which is why the original saves rbx without using it.
// Copies the subtree under pSource, hanging the copy under pParent; returns the copied root (null for none).
// 0x0000000141455390
Node_141455390* sub_0000000141455390(Tree_141455390* pTree, const Node_141455390* pSource, Node_141455390* pParent)
{
    if (!pSource)
        return nullptr;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_141455390 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_141455390* pNode = (Node_141455390*)pfnAlloc(pAllocator, sizeof(Node_141455390), 0x10);
    pNode->tPair.CopyFrom(pSource->tPair);
    pNode->pParent = pParent;
    pNode->pLeft = sub_0000000141455390(pTree, pSource->pLeft, pNode);
    pNode->pRight = sub_0000000141455390(pTree, pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
