using U64 = unsigned long long;

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18
    String_1400357E0(const String_1400357E0& tSource) { sub_000000014005CDB0(this, tSource.pData, tSource.nSize); }
};

struct Tree_140510DA0
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    unsigned char nColor;                   // 0x18
    U64 nSize;                              // 0x20
};
Tree_140510DA0* sub_000000014145F540(Tree_140510DA0* pThis, const Tree_140510DA0* pOther);   // 0x000000014145F540

struct Record_14145F820
{
    String_1400357E0 tName;                 // 0x00
    U64 a28[5];                             // 0x28
    Tree_140510DA0 tTree;                   // 0x50
    U64 a78[7];                             // 0x78

    Record_14145F820(const Record_14145F820& tOther);   // 0x000000014145F820
};

struct IAllocator_415AEB00;
struct AllocatorVtbl_140562AF0{void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned __int64,unsigned __int64);};
struct IAllocator_415AEB00{AllocatorVtbl_140562AF0* pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Node_14145F770
{
    Node_14145F770* pParent;                // 0x00
    Node_14145F770* pLeft;                  // 0x08
    Node_14145F770* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
    Record_14145F820 tValue;                // 0x20
};

struct TreeOwner_14145F770;

// Clones a subtree under pParent: copies the node's record, then its left and right subtrees; null stays null.
// 0x000000014145F770
Node_14145F770* sub_000000014145F770(TreeOwner_14145F770* pTree, const Node_14145F770* pSource, Node_14145F770* pParent)
{
    if (!pSource)
        return nullptr;
    auto allocator = sub_0000000140B3AC60();
    auto allocate = allocator->pVtbl->Allocate;
    Node_14145F770* pCopy = (Node_14145F770*)allocate(allocator, sizeof(Node_14145F770), 16);
    pCopy->tValue.Record_14145F820::Record_14145F820(pSource->tValue);   // non-original: MSVC explicit constructor call (no placement-new null check)
    pCopy->pParent = pParent;
    pCopy->pLeft = sub_000000014145F770(pTree, pSource->pLeft, pCopy);
    pCopy->pRight = sub_000000014145F770(pTree, pSource->pRight, pCopy);
    pCopy->nColor = pSource->nColor;
    return pCopy;
}
