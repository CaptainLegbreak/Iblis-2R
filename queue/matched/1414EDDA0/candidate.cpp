using U64 = unsigned long long;

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18
    String_140035890(const String_140035890& tSource) { sub_000000014005CDA0(this, tSource.pData, tSource.nSize); }
};

struct Tree_14057F7B0
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    unsigned char nColor;                   // 0x18
    U64 nSize;                              // 0x20
};
Tree_14057F7B0* sub_00000001414EDB70(Tree_14057F7B0* pThis, const Tree_14057F7B0* pOther);   // 0x00000001414EDB70

struct Record_1414EDE50
{
    String_140035890 tName;                 // 0x00
    U64 a28[5];                             // 0x28
    Tree_14057F7B0 tTree;                   // 0x50
    U64 a78[7];                             // 0x78

    Record_1414EDE50(const Record_1414EDE50& tOther);   // 0x00000001414EDE50
};

struct IAllocator_415AEB00;
struct AllocatorVtbl_1405D16A0{void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned __int64,unsigned __int64);};
struct IAllocator_415AEB00{AllocatorVtbl_1405D16A0* pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Node_1414EDDA0
{
    Node_1414EDDA0* pParent;                // 0x00
    Node_1414EDDA0* pLeft;                  // 0x08
    Node_1414EDDA0* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
    Record_1414EDE50 tValue;                // 0x20
};

struct TreeOwner_1414EDDA0;

// Clones a subtree under pParent: copies the node's record, then its left and right subtrees; null stays null.
// 0x00000001414EDDA0
Node_1414EDDA0* sub_00000001414EDDA0(TreeOwner_1414EDDA0* pTree, const Node_1414EDDA0* pSource, Node_1414EDDA0* pParent)
{
    if (!pSource)
        return nullptr;
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = allocator->pVtbl->Allocate;
    Node_1414EDDA0* pCopy = (Node_1414EDDA0*)allocate(allocator, sizeof(Node_1414EDDA0), 16);
    pCopy->tValue.Record_1414EDE50::Record_1414EDE50(pSource->tValue);   // non-original: MSVC explicit constructor call (no placement-new null check)
    pCopy->pParent = pParent;
    pCopy->pLeft = sub_00000001414EDDA0(pTree, pSource->pLeft, pCopy);
    pCopy->pRight = sub_00000001414EDDA0(pTree, pSource->pRight, pCopy);
    pCopy->nColor = pSource->nColor;
    return pCopy;
}
