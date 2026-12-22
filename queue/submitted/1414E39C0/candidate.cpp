struct IAllocator_415AEB00;
typedef void* (*AllocFn_1414E39C0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1414E39C0 { void* pSlot0; AllocFn_1414E39C0 pfnAlloc; };
struct IAllocator_415AEB00 { AllocatorVtbl_1414E39C0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                         // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                    // 0x18
};
void sub_000000014005CDA0(String_140035890* pThis, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Pair_1414E39C0
{
    String_140035890 tKey;                 // 0x00
    String_140035890 tValue;                // 0x28

    __forceinline void CopyFrom(const Pair_1414E39C0& o)
    {
        sub_000000014005CDA0(&tKey, o.tKey.pData, o.tKey.nLength);
        sub_000000014005CDA0(&tValue, o.tValue.pData, o.tValue.nLength);
    }
};

// A red-black tree node that maps one string to another.
struct Node_1414E39C0
{
    Node_1414E39C0* pParent;                // 0x00
    Node_1414E39C0* pLeft;                  // 0x08
    Node_1414E39C0* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
    Pair_1414E39C0 tPair;                   // 0x20
};

struct Tree_1414E39C0;

// The key and value are copied through an inlined member of the node's pair: its this-pointer takes rbx (saved, then
// folded away), which is why the original saves rbx without using it.
// Copies the subtree under pSource, hanging the copy under pParent; returns the copied root (null for none).
// 0x00000001414E39C0
Node_1414E39C0* sub_00000001414E39C0(Tree_1414E39C0* pTree, const Node_1414E39C0* pSource, Node_1414E39C0* pParent)
{
    if (!pSource)
        return nullptr;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_1414E39C0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1414E39C0* pNode = (Node_1414E39C0*)pfnAlloc(pAllocator, sizeof(Node_1414E39C0), 0x10);
    pNode->tPair.CopyFrom(pSource->tPair);
    pNode->pParent = pParent;
    pNode->pLeft = sub_00000001414E39C0(pTree, pSource->pLeft, pNode);
    pNode->pRight = sub_00000001414E39C0(pTree, pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
