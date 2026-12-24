struct IAllocator_415AEB00;
typedef void* (*AllocFn_14147EE30)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_14147EE30 { void* pSlot0; AllocFn_14147EE30 pfnAlloc; };
struct IAllocator_415AEB00 { AllocatorVtbl_14147EE30* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_A2CEF0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    wchar_t aInline[16];                    // 0x18
};
void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Pair_14147EE30
{
    Array_A2CEF0 tKey;                 // 0x00
    void* pValue;                           // 0x38

    __forceinline void CopyFrom(const Pair_14147EE30& o)
    {
        sub_00000001409B9FE0(&tKey, o.tKey.pData, o.tKey.nLength);
        pValue = o.pValue;
    }
};

// A red-black tree node keyed by a wide string.
struct Node_14147EE30
{
    Node_14147EE30* pParent;                // 0x00
    Node_14147EE30* pLeft;                  // 0x08
    Node_14147EE30* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
    Pair_14147EE30 tPair;                   // 0x20
};

struct Tree_14147EE30;

// The key and value are copied through an inlined member of the node's pair: its this-pointer takes rbx (saved, then
// folded away), which is why the original saves rbx without using it.
// Copies the subtree under pSource, hanging the copy under pParent; returns the copied root (null for none).
// 0x000000014147EE30
Node_14147EE30* sub_000000014147EE30(Tree_14147EE30* pTree, const Node_14147EE30* pSource, Node_14147EE30* pParent)
{
    if (!pSource)
        return nullptr;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_14147EE30 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_14147EE30* pNode = (Node_14147EE30*)pfnAlloc(pAllocator, sizeof(Node_14147EE30), 0x10);
    pNode->tPair.CopyFrom(pSource->tPair);
    pNode->pParent = pParent;
    pNode->pLeft = sub_000000014147EE30(pTree, pSource->pLeft, pNode);
    pNode->pRight = sub_000000014147EE30(pTree, pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
